use super::Cards;
use crate::effect::{used, Cost, Duty, Effect, Rules, EFFECT, NOTHING};

pub const CARDS: Cards = &[
    (
        "Tremendous Fire",
        used(Effect {
            run: |duel, by| {
                duel.damage(by.user.other(), 1000);
                duel.damage(by.user, 500);
            },
            ..EFFECT
        }),
    ),
    (
        "Cannon Soldier",
        Rules {
            power: Some(Effect { cost: Cost::Tribute(1, |_, _, _| true), run: |duel, by| duel.damage(by.user.other(), 500), ..EFFECT }),
            ..NOTHING
        },
    ),
    (
        "White Magician Pikeru",
        Rules {
            standby: Some(Duty {
                order: 5,
                in_graveyard: false,
                run: |duel, by| {
                    if by.user == duel.active() && by.spot.is_some_and(|spot| duel.works(spot)) {
                        duel.gain_life(by.user, 800);
                    }
                },
            }),
            ..NOTHING
        },
    ),
];
