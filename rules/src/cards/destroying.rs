use super::getting_cards::call_dark_sage;
use super::names::{counts_as, has_effect, is_named};
use super::Cards;
use crate::card::{Attribute, Card, Race};
use crate::duel::{Duel, Position};
use crate::effect::{Cost, Effect, Fits, Targets, Use, EFFECT};
use crate::marks::PlayerMark;
use crate::rules::{on_flip, used, On, Rules, NOTHING};
use crate::table::Spot;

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
    ("Eternal Rest", used(destroy_all(|duel, _, spot| duel.is_face_up(spot) && duel.equips(spot).next().is_some()))),
    ("4-Starred Ladybug of Doom", on_flip(destroy_all(|duel, by, spot| spot.side != by.user && has_four_stars(duel, spot)))),
    ("Old Vindictive Magician", on_flip(destroy_one(|duel, _, spot| duel.monster(spot).is_some()))),
    (
        "Thousand Knives",
        used(Effect {
            can_use: |duel, by| duel.working().any(|spot| spot.side == by.user && counts_as(duel, spot, "Dark Magician")),
            run: destroy_reached,
            ..destroy_one(opponents_monster)
        }),
    ),
    (
        "Tribute to The Doomed",
        used(Effect { cost: Cost::Discard(1), run: destroy_reached, ..destroy_one(|duel, _, spot| duel.monster(spot).is_some()) }),
    ),
    ("Final Destiny", used(Effect { cost: Cost::Discard(5), ..destroy_all(|duel, _, spot| duel.card_at(spot).is_some()) })),
    (
        "Fissure",
        Rules {
            tries_all: true,
            ..used(Effect {
                target: Targets::All(|duel, by, spot| opponents_monster(duel, by, spot) && duel.is_face_up(spot)),
                run: |duel, by| {
                    let mut weakest = duel.fitting(by);
                    let attack = weakest.iter().map(|&spot| duel.stats(spot).attack).min();
                    weakest.retain(|&spot| Some(duel.stats(spot).attack) == attack);
                    if weakest.len() == 1 {
                        duel.destroy(&weakest);
                    } else {
                        duel.ask_spot(by.user, by, weakest, |duel, _, spot| duel.destroy(&[spot]));
                    }
                },
                ..EFFECT
            })
        },
    ),
    (
        "Acid Trap Hole",
        used(Effect {
            target: Targets::OnTable(|duel, _, spot| is_set_monster(duel, spot)),
            run: |duel, by| {
                let Some(target) = duel.target(by).filter(|&target| is_set_monster(duel, target)) else { return };
                if is_named(duel, target, "The Immortal of Thunder") || is_named(duel, target, "Spear Cretin") {
                    duel.flip_at_once(target);
                } else {
                    duel.flip_up(&[target]);
                }
                if duel.stats(target).defense > 2000 {
                    duel.turn_down(target);
                } else {
                    duel.destroy(&[target]);
                }
            },
            ..EFFECT
        }),
    ),
    (
        "Earthshaker",
        used(Effect {
            can_use: |duel, _| duel.monsters().any(|spot| duel.is_face_up(spot)),
            run: |duel, by| {
                duel.ask_attribute(by.user, by, Attribute::ALL.into(), |duel, by, first| {
                    let others = Attribute::ALL.into_iter().filter(|&other| other != first).collect();
                    duel.ask_attribute(by.user, by, others, move |duel, by, second| {
                        duel.ask_attribute(by.user.other(), by, vec![first, second], |duel, _, picked| {
                            duel.destroy_where(|duel, spot| duel.is_face_up(spot) && duel.stats(spot).attribute == picked);
                        });
                    });
                });
            },
            ..EFFECT
        }),
    ),
    (
        "Crush Card",
        used(Effect {
            cost: Cost::Tribute(1, |duel, _, spot| duel.stats(spot).attack <= 1000 && duel.attribute(spot) == Attribute::Dark),
            run: |duel, by| {
                let side = by.user.other();
                let monsters: Vec<Spot> = duel.monsters().filter(|&spot| spot.side == side && duel.stats(spot).attack >= 1500).collect();
                monsters.into_iter().for_each(|spot| duel.destroy(&[spot]));
                duel[side].shuffle_hand = true;
                let in_hand: Vec<Card> = duel[side].hand.iter().copied().filter(|&card| duel.printed(card).attack >= 1500).collect();
                in_hand.into_iter().for_each(|card| duel.throw_away(card));
                duel.mark_player(side, PlayerMark::LosesStrongMonsters, if by.user == duel.active() { 5 } else { 4 });
            },
            ..EFFECT
        }),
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
        "Brotherhood of the Fire Fist - Bear",
        on_flip(Effect {
            target: Targets::OnTable(|duel, by, spot| opponents_monster(duel, by, spot) && is_set_monster(duel, spot)),
            run: |duel, by| {
                let Some(target) = duel.target(by).filter(|&target| is_set_monster(duel, target)) else { return };
                duel.show(|spot| spot == target);
                if duel.card_at(target).is_some_and(|card| has_effect(duel, card)) {
                    duel.destroy(&[target]);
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
                            duel.destroy_where(|duel, spot| spot.side != by.user && duel.monster(spot).is_some());
                            return call_dark_sage(duel, by);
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

fn destroy_reached(duel: &mut Duel, by: &Use) {
    if let Some(target) = duel.reach_target(by) {
        duel.destroy(&[target]);
    }
}

pub fn own_monster(duel: &Duel, by: &Use, spot: Spot) -> bool {
    spot.side == by.user && duel.monster(spot).is_some()
}

pub fn opponents_monster(duel: &Duel, by: &Use, spot: Spot) -> bool {
    spot.side != by.user && duel.monster(spot).is_some()
}

pub fn is_set_monster(duel: &Duel, spot: Spot) -> bool {
    duel.monster(spot).is_some_and(|monster| monster.position == Position::Set)
}

pub fn is_face_up(duel: &Duel, spot: Spot, race: Race) -> bool {
    duel.monster(spot).is_some() && duel.is_face_up(spot) && duel.race(spot) == race
}

fn has_four_stars(duel: &Duel, spot: Spot) -> bool {
    duel.monster(spot).is_some_and(|monster| monster.position.is_face_up() && duel.printed(monster.card).level == 4)
}
