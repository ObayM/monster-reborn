use super::Cards;
use crate::duel::{Duel, Position, Side};
use crate::effect::{used, Effect, Moment, EFFECT};
use crate::table::Spot;

pub const CARDS: Cards = &[(
    "Mirror Force",
    used(Effect {
        can_use: |duel, by| {
            let attacked = matches!(by.moment, Some(Moment::Attack { attacker, .. }) if attacker.side != by.user);
            attacked && duel.monsters().any(|spot| is_attacking(duel, spot, by.user.other()))
        },
        run: |duel, by| duel.destroy_where(|duel, spot| is_attacking(duel, spot, by.user.other())),
        ..EFFECT
    }),
)];

fn is_attacking(duel: &Duel, spot: Spot, side: Side) -> bool {
    spot.side == side && duel.monster(spot).is_some_and(|monster| monster.position == Position::Attack)
}
