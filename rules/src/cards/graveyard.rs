use super::Cards;
use crate::effect::{used, Effect, Targets, EFFECT};

pub const CARDS: Cards = &[(
    "Monster Reborn",
    used(Effect {
        can_use: |duel, by| duel[by.user].free_zone().is_some(),
        target: Targets::InGraveyard(|duel, by, card| duel.is_revivable(by.user, card)),
        run: |duel, by| {
            if let Some(target) = by.targets.first() {
                duel.revive(by, target.card);
            }
        },
        ..EFFECT
    }),
)];
