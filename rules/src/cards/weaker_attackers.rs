use super::{duty, upkeep, Cards};
use crate::duel::Duel;
use crate::effect::{Effect, Moment, Use, EFFECT};
use crate::marks::PlayerMark;
use crate::rules::{used, On, Rules};
use crate::table::Spot;
use crate::worth::Change;

/// Traps that make the other player's attacking monsters weaker.
pub const CARDS: Cards = &[
    (
        "Mirror Wall",
        Rules {
            toll: Some(|duel, from, attacker| {
                if let Some(card) = duel.card_at(from).filter(|_| attacker.side != from.side) {
                    halve_attacker(duel, &Use::new(card, from.side, Some(from), &EFFECT), attacker);
                }
            }),
            tied_change: Some(|_, _, _| Change::HalveAttack),
            standby: upkeep::<2000>(),
            ..used(Effect {
                run: |duel, by| opposing_attacker(by).into_iter().for_each(|attacker| halve_attacker(duel, by, attacker)),
                ..EFFECT
            })
        },
    ),
    (
        "Fairy Box",
        Rules {
            on: &[(On::OpponentAttacks, STOP_BY_COIN)],
            tied_change: Some(|_, _, _| Change::Attack(0)),
            standby: upkeep::<500>(),
            battle_end: duty(200, |duel, by| {
                if !duel.has_mark(duel.active(), PlayerMark::OneMoreBattle) {
                    by.spot.into_iter().for_each(|spot| duel.untie(spot));
                }
            }),
            ..used(STOP_BY_COIN)
        },
    ),
];

const STOP_BY_COIN: Effect = Effect {
    run: |duel, by| {
        let Some(attacker) = opposing_attacker(by).filter(|_| duel.is_there(by)) else { return };
        duel.toss_coin(by.user, by, move |duel, by, is_right| {
            if is_right {
                duel.tie(by, attacker);
            }
        });
    },
    ..EFFECT
};

fn opposing_attacker(by: &Use) -> Option<Spot> {
    match by.moment {
        Some(Moment::Attack { attacker, .. }) if attacker.side != by.user => Some(attacker),
        _ => None,
    }
}

/// Only once for each wall, and for as long as it's out.
fn halve_attacker(duel: &mut Duel, by: &Use, attacker: Spot) {
    if by.spot.is_some_and(|wall| !duel.is_tied(wall, attacker)) {
        duel.tie(by, attacker);
    }
}
