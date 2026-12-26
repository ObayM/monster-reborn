use super::Cards;
use crate::card::Kind;
use crate::effect::{used, Cost, Effect, EFFECT};

pub const CARDS: Cards = &[
    (
        "Seven Tools of the Bandit",
        used(Effect {
            can_use: |duel, by| duel.answered(by).is_some_and(|link| matches!(duel.kind(link.by.card), Kind::Trap(_))),
            cost: Cost::Life(1000),
            run: |duel, by| duel.negate_and_destroy(by),
            ..EFFECT
        }),
    ),
    (
        "Magic Jammer",
        used(Effect {
            can_use: |duel, by| duel.answered(by).is_some_and(|link| matches!(duel.kind(link.by.card), Kind::Spell(_))),
            cost: Cost::Discard(1),
            run: |duel, by| duel.negate_and_destroy(by),
            ..EFFECT
        }),
    ),
];
