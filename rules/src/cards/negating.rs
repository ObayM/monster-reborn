use super::{upkeep, Cards};
use crate::card::Kind;
use crate::effect::{used, Act, Rules, EFFECT, NOTHING};

pub const CARDS: Cards = &[
    (
        "Jinzo",
        Rules {
            negates: Some(|duel, _, spot| duel.card_at(spot).is_some_and(|card| matches!(duel.kind(card), Kind::Trap(_)))),
            forbids: Some(|duel, _, act| matches!(act, Act::Use(card) if matches!(duel.kind(card), Kind::Trap(_)))),
            ..NOTHING
        },
    ),
    (
        "Imperial Order",
        Rules {
            negates: Some(|duel, _, spot| duel.spell(spot).is_some_and(|spell| !matches!(duel.kind(spell.card), Kind::Trap(_)))),
            standby: upkeep::<700>(),
            ..used(EFFECT)
        },
    ),
];
