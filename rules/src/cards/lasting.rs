use super::{upkeep, Cards};
use crate::effect::{used, Act, Duty, Effect, Nature, Rules, Targets, EFFECT};

pub const CARDS: Cards = &[
    (
        "Gravity Bind",
        Rules { forbids: Some(|duel, _, act| matches!(act, Act::Attack(spot) if duel.stats(spot).level >= 4)), ..used(EFFECT) },
    ),
    (
        "Messenger of Peace",
        Rules {
            forbids: Some(|duel, _, act| matches!(act, Act::DeclareAttack(spot) if duel.stats(spot).attack >= 1500)),
            standby: upkeep::<100>(),
            ..used(EFFECT)
        },
    ),
    (
        "Swords of Revealing Light",
        Rules {
            stays: true,
            forbids: Some(|duel, from, act| {
                let counts = duel.state(from).is_some_and(|state| state.turns < 3);
                counts && matches!(act, Act::DeclareAttack(spot) if spot.side != from.side)
            }),
            end: Some(Duty {
                order: 4,
                in_graveyard: false,
                run: |duel, by| {
                    let (Some(spot), true) = (by.spot, by.user != duel.active()) else { return };
                    let Some(state) = duel.state_mut(spot) else { return };
                    state.turns += 1;
                    if state.turns == 3 {
                        duel.destroy(&[spot]);
                    }
                },
            }),
            ..used(Effect {
                run: |duel, by| {
                    let monsters: Vec<_> = duel.monsters().filter(|spot| spot.side != by.user).collect();
                    monsters.into_iter().for_each(|spot| duel.flip_up(spot));
                },
                ..EFFECT
            })
        },
    ),
    (
        "DNA Surgery",
        Rules {
            makes: Some(|duel, from, _| duel.state(from)?.declared),
            ..used(Effect {
                target: Targets::Ask(|duel, by| {
                    duel.ask_race(by.user, by, |duel, by, race| {
                        if let Some(state) = duel.own_state(by) {
                            state.declared = Some(Nature::Race(race));
                        }
                    });
                }),
                ..EFFECT
            })
        },
    ),
];
