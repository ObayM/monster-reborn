use super::destroying::{is_face_up, opponents_monster};
use super::names::{is_named, is_token};
use super::Cards;
use crate::card::Race;
use crate::duel::{Duel, Position};
use crate::effect::{Cost, Effect, Moment, Targets, Use, EFFECT};
use crate::rules::{on_flip, used, Act, Rules, Settling};
use crate::table::Spot;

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
        "Darkness Approaches",
        used(Effect {
            can_use: |duel, _| duel.allows(Act::FaceDown),
            cost: Cost::Discard(2),
            target: Targets::OnTable(|duel, _, spot| duel.monster(spot).is_some() && duel.is_face_up(spot) && !is_token(duel, spot)),
            run: |duel, by| {
                if let Some(target) = duel.target(by).filter(|_| duel.allows(Act::FaceDown)) {
                    duel.turn_down(target);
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
                if let Some(target) = duel.reach_target(by).filter(|&spot| duel.is_defending(spot)) {
                    duel.flip_to_attack(target);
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
            run: |duel, by| duel.flip_up(&duel.fitting(by)),
            ..EFFECT
        }),
    ),
    (
        "Shadow of Eyes",
        Rules {
            fits: |moment| matches!(moment, Moment::Set(_)),
            ..used(Effect {
                can_use: |duel, by| !just_set(duel, by).is_empty(),
                target: Targets::Ask(|duel, by| duel.target_one_of(by, just_set(duel, by))),
                run: |duel, by| {
                    let is_set = |&spot: &Spot| duel.monster(spot).is_some_and(|monster| monster.position == Position::Set);
                    if let Some(target) = duel.target(by).filter(is_set) {
                        duel.switch_to(target, Position::Attack);
                    }
                },
                ..EFFECT
            })
        },
    ),
    (
        "Dragon Capture Jar",
        Rules {
            forbids: Some(|duel, _, act| matches!(act, Act::ChangePosition(spot) if is_face_up(duel, spot, Race::Dragon))),
            settles: Some(Settling { order: 1, run: |duel, _| turn_dragons(duel, Position::Attack, Position::Defense) }),
            ..used(EFFECT)
        },
    ),
    ("The Stern Mystic", on_flip(Effect { run: |duel, _| duel.show(|_| true), ..EFFECT })),
    (
        "Dragon Piper",
        on_flip(Effect {
            run: |duel, _| {
                let is_jar = |duel: &Duel, spot| duel.is_face_up(spot) && is_named(duel, spot, "Dragon Capture Jar");
                if duel.table().any(|spot| is_jar(duel, spot)) {
                    duel.destroy_where(is_jar);
                    turn_dragons(duel, Position::Defense, Position::Attack);
                }
            },
            ..EFFECT
        }),
    ),
];

/// The monsters the other player just set.
fn just_set(duel: &Duel, by: &Use) -> Vec<Spot> {
    let set = duel.moments.iter().filter_map(|moment| if let Moment::Set(spot) = moment { Some(*spot) } else { None });
    let is_set = |spot| duel.monster(spot).is_some_and(|monster| monster.position == Position::Set);
    set.filter(|&spot| spot.side != by.user && is_set(spot) && duel.allows(Act::Target(spot, by.card))).collect()
}

/// Whether there were any face-up dragons in this position.
fn turn_dragons(duel: &mut Duel, from: Position, to: Position) -> bool {
    let is_turned = |&spot: &Spot| duel.monster(spot).is_some_and(|monster| monster.position == from) && duel.race(spot) == Race::Dragon;
    let dragons: Vec<Spot> = duel.monsters().filter(is_turned).collect();
    dragons.iter().for_each(|&spot| duel.switch_to(spot, to));
    !dragons.is_empty()
}
