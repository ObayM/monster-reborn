use super::equips::{anyone, equip, PUT_ON};
use super::Cards;
use crate::card::Race;
use crate::duel::{Duel, Event};
use crate::effect::Effect;
use crate::rules::{used, Act, Duty, Equip, Rules};
use crate::table::Spot;
use crate::worth::Change;

/// Equips for the opponent's monsters.
pub const CARDS: Cards = &[
    (
        "Snatch Steal",
        Rules {
            equip: Some(Equip {
                fits: |_, from, spot| spot.side != from.side,
                sticks: true,
                change: |_, from, _| Change::Control(from.side),
            }),
            standby: Some(Duty {
                order: 20,
                in_graveyard: false,
                run: |duel, by| {
                    if by.user != duel.active() && by.spot.is_some_and(|spot| duel.works(spot)) {
                        duel.gain_life(by.user.other(), 1000);
                    }
                },
            }),
            ..used(Effect {
                can_use: |duel, by| duel.free_zone(by.user).is_some(),
                // when the monster is gone it stays on the table for nothing
                run: |duel, by| {
                    if duel.target(by).is_some() {
                        duel.equip(by);
                    }
                },
                ..PUT_ON
            })
        },
    ),
    (
        "Ekibyo Drakmord",
        Rules {
            forbids: Some(|duel, from, act| matches!(act, Act::Attack(spot) if duel.equipped(from) == Some(spot))),
            end: Some(Duty { order: 5, in_graveyard: false, run: |duel, by| by.spot.into_iter().for_each(|spot| infect(duel, spot)) }),
            watches: Some(|duel, from, event| {
                let has_changed = matches!(event, Event::ChangedSides { to, .. } if duel.equipped(from) == Some(to));
                if let Some(state) = duel.state_mut(from).filter(|_| has_changed) {
                    state.turns = 0;
                }
            }),
            ..equip(anyone, no_change)
        },
    ),
    (
        "Nightmare Wheel",
        Rules {
            // the original takes it for a spell here
            forbids: Some(
                |duel, from, act| matches!(act, Act::Attack(spot) if duel.equipped(from) == Some(spot) && !duel.ignores_spells(spot)),
            ),
            standby: Some(Duty {
                order: 9,
                in_graveyard: false,
                run: |duel, by| {
                    let wheel = by.spot.filter(|&spot| by.user == duel.active() && duel.works(spot));
                    if let Some(monster) = wheel.and_then(|wheel| duel.equipped(wheel)) {
                        duel.damage(monster.side, 500);
                    }
                },
            }),
            ..equip(anyone, no_change)
        },
    ),
    (
        "Paralyzing Potion",
        Rules {
            forbids: Some(|duel, from, act| matches!(act, Act::DeclareAttack(spot) if duel.equipped(from) == Some(spot))),
            ..equip(|duel, _, spot| duel.race(spot) != Race::Machine, no_change)
        },
    ),
    (
        "Ring of Magnetism",
        Rules {
            draws_attack: Some(|duel, from, spot| duel.equipped(from) == Some(spot)),
            ..equip(|_, from, spot| spot.side == from.side, |_, _, _| Change::Add(-500, -500))
        },
    ),
];

fn no_change(_: &Duel, _: Spot, _: Spot) -> Change {
    Change::Nothing
}

/// Counts the turns of the player who has the monster.
fn infect(duel: &mut Duel, spot: Spot) {
    let Some(monster) = duel.equipped(spot).filter(|monster| monster.side == duel.active()) else { return };
    let Some(state) = duel.state_mut(spot) else { return };
    state.turns += 1;
    if state.turns == 2 && duel.works(spot) && !duel.is_turn_skipped() && !duel.ignores_spells(monster) {
        duel.untie(spot);
        duel.destroy(&[monster]);
        duel.return_to_hand(&[spot]);
    }
}
