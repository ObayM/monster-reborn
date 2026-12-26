use super::destroying::opponents_monster;
use super::Cards;
use crate::duel::Position;
use crate::effect::{on_flip, used, Cost, Effect, Targets, EFFECT};

pub const CARDS: Cards = &[
    (
        "Bite Shoes",
        on_flip(Effect {
            target: Targets::OnTable(|duel, _, spot| duel.monster(spot).is_some() && duel.is_face_up(spot)),
            run: |duel, by| {
                if let Some(target) = duel.target(by) {
                    duel.change_position(target);
                }
            },
            ..EFFECT
        }),
    ),
    (
        "Enemy Controller",
        used(Effect {
            target: Targets::OnTable(|duel, by, spot| {
                spot.side != by.user && duel.monster(spot).is_some_and(|monster| monster.position == Position::Attack)
            }),
            run: |duel, by| {
                if let Some(target) = duel.target(by).filter(|&spot| !duel.is_defending(spot)) {
                    duel.change_position(target);
                }
            },
            ..EFFECT
        }),
    ),
    (
        "Stop Defense",
        used(Effect {
            target: Targets::OnTable(|duel, by, spot| opponents_monster(duel, by, spot) && duel.is_defending(spot)),
            run: |duel, by| {
                let Some(target) = duel.target(by).filter(|&spot| duel.is_defending(spot)) else { return };
                let was_set = !duel.is_face_up(target);
                duel.switch_to(target, Position::Attack);
                if was_set {
                    duel.start_flip_effect(by.targets[0].card, target);
                }
            },
            ..EFFECT
        }),
    ),
    (
        "Seal of the Ancients",
        used(Effect {
            can_use: |duel, by| duel.table().any(|spot| spot.side != by.user && duel.card_at(spot).is_some() && !duel.is_face_up(spot)),
            cost: Cost::Life(1000),
            ..EFFECT
        }),
    ),
    (
        "Dark-Piercing Light",
        used(Effect {
            target: Targets::All(|duel, by, spot| opponents_monster(duel, by, spot) && !duel.is_face_up(spot)),
            run: |duel, by| duel.fitting(by).into_iter().for_each(|spot| duel.flip_up(spot)),
            ..EFFECT
        }),
    ),
];
