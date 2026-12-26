use super::Cards;
use crate::card::Kind;
use crate::duel::Duel;
use crate::effect::{used, Cost, Effect, Use, EFFECT};

pub const CARDS: Cards = &[
    (
        "Seven Tools of the Bandit",
        used(Effect {
            can_use: |duel, by| answers(duel, by, |kind| matches!(kind, Kind::Trap(_))),
            cost: Cost::Life(1000),
            run: |duel, by| duel.negate_and_destroy(by),
            ..EFFECT
        }),
    ),
    (
        "Magic Jammer",
        used(Effect {
            can_use: |duel, by| answers(duel, by, |kind| matches!(kind, Kind::Spell(_))),
            cost: Cost::Discard(1),
            run: |duel, by| duel.negate_and_destroy(by),
            ..EFFECT
        }),
    ),
];

/// Whether it answers such a card on the table. What a card does from the graveyard can't be stopped, and neither can one
/// that was out before.
fn answers(duel: &Duel, by: &Use, fits: fn(Kind) -> bool) -> bool {
    duel.answered(by).is_some_and(|link| link.by.spot.is_some() && !link.by.is_power && fits(duel.kind(link.by.card)))
}
