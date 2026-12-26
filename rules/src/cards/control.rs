use super::destroying::{opponents_monster, own_monster};
use super::Cards;
use crate::duel::{Duel, Phase};
use crate::effect::{Cost, Effect, Moment, Targets, Use, EFFECT};
use crate::rules::{on_flip, used, Rules};
use crate::table::Spot;
use crate::worth::Change;

pub const CARDS: Cards = &[
    (
        "Change of Heart",
        used(Effect {
            can_use: |duel, by| duel.free_zone(by.user).is_some(),
            target: Targets::OnTable(opponents_monster),
            run: |duel, by| {
                if let Some(target) = duel.reach_target(by) {
                    duel.take_control(by, target);
                }
            },
            ..EFFECT
        }),
    ),
    (
        "Magic-Arm Shield",
        used(Effect {
            can_use: |duel, by| {
                let is_attacked = matches!(by.moment, Some(Moment::Attack { attacker, .. }) if attacker.side != by.user);
                is_attacked && duel[by.user].has_monsters() && duel.free_zone(by.user).is_some()
            },
            target: Targets::OnTable(another_attacker),
            run: |duel, by| {
                let Some(attacker) = duel.declared_attack().map(|fight| fight.attacker.spot) else { return };
                let target = duel.target(by).filter(|&target| duel[by.user].has_monsters() && another_attacker(duel, by, target));
                let shield = target.and_then(|target| duel.take_for_battle(by, target));
                if let Some(shield) = shield.filter(|_| duel.can_attack(attacker)) {
                    duel.redirect_attack(shield);
                }
            },
            ..EFFECT
        }),
    ),
    (
        "Mutant Mindmaster",
        on_flip(Effect {
            can_use: |duel, _| duel.phase() != Phase::Battle,
            cost: Cost::Other(|duel, by| {
                if !by.spot.is_some_and(|spot| duel.is_face_up(spot)) {
                    duel.not_paid();
                }
            }),
            target: Targets::OnTable(opponents_monster),
            run: |duel, by| {
                let own = by.spot.filter(|&spot| duel.is_there(by) && duel.is_face_up(spot));
                if let (Some(own), Some(target)) = (own, duel.target(by)) {
                    duel.swap_monsters(by, own, target);
                }
            },
            ..EFFECT
        }),
    ),
    (
        "Mystic Box",
        Rules {
            tries_all: true,
            ..used(Effect {
                target: Targets::Each(&[opponents_monster, own_monster]),
                run: |duel, by| {
                    let [target, gift] = duel.all_targets(by)[..] else { return };
                    duel.destroy(&[target]);
                    let is_gone = duel.monster(target).is_none();
                    match duel.free_zone(target.side) {
                        _ if is_gone => duel.give_away(by, gift, target),
                        Some(zone) => duel.give_away(by, gift, Spot::monster(target.side, zone)),
                        None => duel.mark_for_good(by, gift, Change::Control(target.side)),
                    }
                },
                ..EFFECT
            })
        },
    ),
];

/// A face-up monster on the attacker's side that isn't the attacker.
pub fn another_attacker(duel: &Duel, by: &Use, spot: Spot) -> bool {
    let is_attacker = matches!(by.moment, Some(Moment::Attack { attacker, .. }) if attacker == spot);
    opponents_monster(duel, by, spot) && duel.is_face_up(spot) && !is_attacker
}
