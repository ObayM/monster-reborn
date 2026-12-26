use super::Cards;
use crate::effect::{used, Effect, Targets, EFFECT};

pub const CARDS: Cards = &[(
    "Change of Heart",
    used(Effect {
        can_use: |duel, by| duel[by.user].free_zone().is_some(),
        target: Targets::OnTable(|duel, by, spot| spot.side != by.user && duel.monster(spot).is_some()),
        run: |duel, by| {
            if let Some(target) = duel.target(by) {
                duel.take_control(by, target);
            }
        },
        ..EFFECT
    }),
)];
