use crate::card::Race;
use crate::duel::Duel;
use crate::effect::{on_flip, used, Cost, Effect, Fits, How, Moment, On, Rules, Targets, Use, EFFECT, NOTHING};
use crate::table::Spot;
use super::Cards;
use super::names::counts_as;

pub const CARDS: Cards = &[
    ("Dark Hole", used(destroy_all(|duel, _, spot| duel.monster(spot).is_some()))),
    ("Raigeki", used(destroy_all(|duel, by, spot| spot.side != by.user && duel.monster(spot).is_some()))),
    ("Warrior Elimination", used(destroy_all(|duel, _, spot| is_face_up(duel, spot, Race::Warrior)))),
    ("Eradicating Aerosol", used(destroy_all(|duel, _, spot| is_face_up(duel, spot, Race::Insect)))),
    ("Stain Storm", used(destroy_all(|duel, _, spot| is_face_up(duel, spot, Race::Machine)))),
    ("Breath of Light", used(destroy_all(|duel, _, spot| is_face_up(duel, spot, Race::Rock)))),
    ("Eternal Draught", used(destroy_all(|duel, _, spot| is_face_up(duel, spot, Race::Fish)))),
    ("Last Day of Witch", used(destroy_all(|duel, _, spot| is_face_up(duel, spot, Race::Spellcaster)))),
    ("Exile of the Wicked", used(destroy_all(|duel, _, spot| is_face_up(duel, spot, Race::Fiend)))),
    ("4-Starred Ladybug of Doom", on_flip(destroy_all(|duel, by, spot| spot.side != by.user && has_four_stars(duel, spot)))),
    ("Old Vindictive Magician", on_flip(destroy_one(|duel, _, spot| duel.monster(spot).is_some()))),
    (
        "Thousand Knives",
        used(Effect {
            can_use: |duel, by| duel.working().any(|spot| spot.side == by.user && counts_as(duel, spot, "Dark Magician")),
            ..destroy_one(opponents_monster)
        }),
    ),
    (
        "Tribute to The Doomed",
        used(Effect {
            cost: Cost::Discard(1),
            target: Targets::OnTable(|duel, _, spot| duel.monster(spot).is_some()),
            run: destroy_target,
            ..EFFECT
        }),
    ),
    (
        "Final Destiny",
        used(Effect {
            can_use: |duel, _| duel.table().any(|spot| duel.card_at(spot).is_some()),
            cost: Cost::Discard(5),
            run: |duel, _| duel.destroy_where(|_, _| true),
            ..EFFECT
        }),
    ),
    (
        "Trap Hole",
        Rules {
            fits: |moment| matches!(moment, Moment::Summoned { how: How::Normal | How::Flip, .. }),
            ..used(Effect {
                can_use: |duel, by| trapped(duel, by).is_some(),
                run: |duel, by| {
                    if let Some(spot) = trapped(duel, by) {
                        duel.destroy(&[spot]);
                    }
                },
                ..EFFECT
            })
        },
    ),
    (
        "Two-Pronged Attack",
        used(Effect {
            target: Targets::Each(&[own_monster, own_monster, opponents_monster]),
            run: |duel, by| {
                let targets = duel.all_targets(by);
                if targets.len() == 3 {
                    duel.destroy(&targets);
                }
            },
            ..EFFECT
        }),
    ),
    (
        "Share the Pain",
        used(Effect {
            can_use: |duel, by| !duel.possible_tributes(by.user.other()).is_empty(),
            cost: Cost::Tribute(1, |_, _, _| true),
            run: |duel, by| duel.ask_tribute(by.user.other(), by),
            ..EFFECT
        }),
    ),
    (
        "Dream Clown",
        Rules {
            on: &[(
                On::ToDefense,
                Effect { can_use: |duel, by| by.spot.is_some_and(|spot| duel.is_face_up(spot)), ..destroy_one(opponents_monster) },
            )],
            ..NOTHING
        },
    ),
    (
        "Barrel Dragon",
        Rules {
            power: Some(Effect {
                once_a_turn: true,
                run: |duel, by| {
                    let Some(target) = duel.target(by) else {
                        if let Some(state) = duel.own_state(by) {
                            state.was_used = false;
                        }
                        return;
                    };
                    let heads = (0..3).filter(|_| duel.roll(2) == 0).count();
                    if heads >= 2 {
                        duel.destroy(&[target]);
                    }
                },
                ..destroy_one(opponents_monster)
            }),
            ..NOTHING
        },
    ),
    (
        "Time Wizard",
        Rules {
            power: Some(Effect {
                can_use: |duel, by| duel[by.user.other()].has_monsters(),
                once_a_turn: true,
                run: |duel, by| {
                    duel.toss_coin(by.user, by, |duel, by, won| {
                        if won {
                            return duel.destroy_where(|duel, spot| spot.side != by.user && duel.monster(spot).is_some());
                        }
                        let own = |spot: &Spot| spot.side == by.user;
                        let attack: u32 = duel.monsters().filter(own).map(|spot| duel.stats(spot).attack as u32).sum();
                        duel.destroy_where(|duel, spot| spot.side == by.user && duel.monster(spot).is_some());
                        duel.damage(by.user, (attack / 2) as u16);
                    });
                },
                ..EFFECT
            }),
            ..NOTHING
        },
    ),
];

pub const fn destroy_all(which: Fits) -> Effect {
    Effect { target: Targets::All(which), run: |duel, by| duel.destroy(&duel.fitting(by)), ..EFFECT }
}

pub const fn destroy_one(which: Fits) -> Effect {
    Effect { target: Targets::OnTable(which), run: destroy_target, ..EFFECT }
}

fn destroy_target(duel: &mut Duel, by: &Use) {
    if let Some(target) = duel.target(by) {
        duel.destroy(&[target]);
    }
}

fn own_monster(duel: &Duel, by: &Use, spot: Spot) -> bool {
    spot.side == by.user && duel.monster(spot).is_some()
}

pub fn opponents_monster(duel: &Duel, by: &Use, spot: Spot) -> bool {
    spot.side != by.user && duel.monster(spot).is_some()
}

fn is_face_up(duel: &Duel, spot: Spot, race: Race) -> bool {
    duel.monster(spot).is_some() && duel.is_face_up(spot) && duel.race(spot) == race
}

fn has_four_stars(duel: &Duel, spot: Spot) -> bool {
    duel.monster(spot).is_some_and(|monster| monster.position.is_face_up() && duel.printed(monster.card).level == 4)
}

/// Where the monster that was just summoned lies, if Trap Hole takes it.
fn trapped(duel: &Duel, by: &Use) -> Option<Spot> {
    match by.moment {
        Some(Moment::Summoned { spot, card, how: How::Normal | How::Flip }) => {
            let still_there = duel.card_at(spot) == Some(card) && duel.is_face_up(spot);
            (still_there && spot.side != by.user && duel.stats(spot).attack >= 1000).then_some(spot)
        }
        _ => None,
    }
}
