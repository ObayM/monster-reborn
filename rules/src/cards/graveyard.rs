use super::Cards;
use crate::effect::{used, Effect, Targets, EFFECT};

pub const CARDS: Cards = &[(
    "Monster Reborn",
    used(Effect {
        can_use: |duel, by| duel[by.user].free_zone().is_some(),
        target: Targets::InGraveyard(|duel, _, card| duel.kind(card).is_monster()),
        run: |duel, by| {
            if let Some(target) = by.targets.first() {
                duel.revive(by.user, target.card);
            }
        },
        ..EFFECT
    }),
)];
