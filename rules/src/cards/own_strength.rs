use super::names::{is_named, same_name};
use super::{weaken_winner, Cards};
use crate::card::{Card, Race};
use crate::duel::{Duel, Event, Position, Side};
use crate::effect::{Effect, How, Moment, EFFECT};
use crate::fighting::{Fighting, PLAIN};
use crate::rules::{on_flip, used, Duty, On, Rules, NOTHING};
use crate::table::Spot;
use crate::worth::Change;

pub const CARDS: Cards = &[
    ("Machine King", itself(|duel, _| Change::Add(100 * with_race(duel, Race::Machine), 0))),
    ("Botanical Lion", itself(|duel, _| Change::Add(100 * with_race(duel, Race::Plant), 0))),
    (
        "Berserk Dragon",
        Rules {
            watches: Some(destroy_if_normal_summoned),
            ..itself(|duel, spot| Change::Add(if opponents(duel, spot) > 0 { -1000 } else { 0 }, 0))
        },
    ),
    (
        "Rare Metal Dragon",
        Rules { watches: Some(destroy_if_normal_summoned), ..itself(|duel, spot| Change::Add(-200 * opponents(duel, spot), 0)) },
    ),
    ("Amazoness Tiger", itself(|duel, spot| Change::Add(500 * own(duel, spot.side, "Amazoness Paladin"), 0))),
    ("Amazoness Paladin", itself(|duel, spot| Change::Add(500 * own(duel, spot.side, "Amazoness Tiger"), 0))),
    (
        "Harpie's Pet Dragon",
        itself(|duel, _| {
            let harpies = [Side::A, Side::B].map(|side| own(duel, side, "Harpie Lady") + own(duel, side, "Cyber Harpie Lady"));
            let more = 300 * harpies.iter().sum::<i32>();
            Change::Add(more, more)
        }),
    ),
    ("Red-Eyes Darkness Dragon", itself(|duel, spot| Change::Add(100 * buried(duel, spot.side, |_, _| true), 0))),
    (
        "Buster Blader",
        itself(|duel, spot| {
            let other = spot.side.other();
            let is_dragon = |spot: &Spot| spot.side == other && duel.is_face_up(*spot) && duel.race(*spot) == Race::Dragon;
            let dead = buried(duel, other, |duel, card| duel.printed(card).race == Race::Dragon);
            Change::Add(500 * (dead + duel.monsters().filter(is_dragon).count() as i32), 0)
        }),
    ),
    (
        "Dark Magician Girl",
        itself(|duel, _| {
            const MASTERS: &[&str] = &["Dark Magician", "Magician of Black Chaos", "Skilled Dark Magician", "Dark Eradicator Warlock"];
            let masters = [Side::A, Side::B].map(|side| buried(duel, side, |duel, card| MASTERS.contains(&duel.name(card))));
            Change::Add(300 * masters.iter().sum::<i32>(), 0)
        }),
    ),
    (
        "Muka Muka",
        itself(|duel, spot| {
            let more = 300 * duel[spot.side].hand.len() as i32;
            Change::Add(more, more)
        }),
    ),
    (
        "Infernal Incinerator",
        itself(|duel, spot| {
            let less = -400 * duel[spot.side].hand.len() as i32;
            Change::Add(less, less)
        }),
    ),
    (
        "Fairy King Truesdale",
        Rules {
            change: Some(|duel, from, spot| {
                let in_defense = duel.monster(from).is_some_and(|monster| monster.position == Position::Defense);
                if in_defense && spot.side == from.side && duel.race(spot) == Race::Plant {
                    Change::Add(500, 500)
                } else {
                    Change::Nothing
                }
            }),
            ..NOTHING
        },
    ),
    (
        "The Fang of Critias",
        Rules {
            on: &[(
                On::NormalSummoned,
                Effect {
                    run: |duel, by| {
                        if let Some(state) = duel.own_state(by) {
                            (state.is_spent, state.turns) = (true, 1);
                        }
                    },
                    ..EFFECT
                },
            )],
            // turns: 1 until the end of the turn it was summoned in, 3 from the end of its player's next one
            end: Some(Duty {
                order: 2,
                in_graveyard: false,
                run: |duel, by| {
                    let is_own_turn = by.user == duel.active();
                    let Some(state) = duel.own_state(by) else { return };
                    if state.turns == 1 || state.turns == 2 && is_own_turn {
                        state.turns += 1;
                    }
                },
            }),
            ..itself(|duel, spot| {
                let Some((state, card)) = duel.state(spot).zip(duel.card_at(spot)).filter(|(state, _)| state.is_spent) else {
                    return Change::Nothing;
                };
                let printed = duel.printed(card);
                let change = |points: u16| if state.turns == 3 { points as i32 * 2 } else { points.div_ceil(2) as i32 };
                Change::Base(change(printed.attack), change(printed.defense))
            })
        },
    ),
    (
        "Slate Warrior",
        Rules {
            own_change: Some(|duel, spot| {
                let is_stopped = duel.monsters().any(|other| duel.is_face_up(other) && is_named(duel, other, "Harpie Lady 2"));
                if duel.state(spot).is_some_and(|state| state.is_spent) && !is_stopped {
                    Change::Add(500, 500)
                } else {
                    Change::Nothing
                }
            }),
            fighting: Fighting { at_the_end: weaken_winner, ..PLAIN },
            ..on_flip(Effect {
                run: |duel, by| {
                    if let Some(state) = duel.own_state(by) {
                        state.is_spent = true;
                    }
                },
                ..EFFECT
            })
        },
    ),
    (
        "Aqua Chorus",
        Rules {
            change: Some(|duel, _, spot| {
                let Some(card) = duel.card_at(spot) else { return Change::Nothing };
                let is_twin = |other| {
                    other != spot && duel.is_face_up(other) && duel.card_at(other).is_some_and(|other| same_name(duel, other, card))
                };
                if duel.monsters().any(is_twin) {
                    Change::Add(500, 500)
                } else {
                    Change::Nothing
                }
            }),
            fits: |moment| matches!(moment, Moment::Met { .. }),
            ..used(EFFECT)
        },
    ),
];

/// A monster that's worth more or less than it says.
const fn itself(own_change: fn(&Duel, Spot) -> Change) -> Rules {
    Rules { own_change: Some(own_change), ..NOTHING }
}

fn destroy_if_normal_summoned(duel: &mut Duel, own: Spot, event: Event) {
    if matches!(event, Event::Summoned { spot, how: How::Normal, .. } if spot == own) {
        duel.destroy(&[own]);
    }
}

/// How many monsters that fit lie in a player's graveyard.
fn buried(duel: &Duel, side: Side, fits: fn(&Duel, Card) -> bool) -> i32 {
    duel[side].graveyard.iter().filter(|&&card| duel.kind(card).is_monster() && fits(duel, card)).count() as i32
}

fn opponents(duel: &Duel, spot: Spot) -> i32 {
    duel.monsters().filter(|other| other.side != spot.side).count() as i32
}

pub fn with_race(duel: &Duel, race: Race) -> i32 {
    duel.monsters().filter(|&spot| duel.is_face_up(spot) && duel.race(spot) == race).count() as i32
}

/// How many cards with this name a player has face up.
fn own(duel: &Duel, side: Side, name: &str) -> i32 {
    let named = |&spot: &Spot| spot.side == side && duel.is_face_up(spot) && is_named(duel, spot, name);
    duel.monsters().filter(named).count() as i32
}
