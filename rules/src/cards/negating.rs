use super::names::{is_flip_monster, is_named};
use super::{upkeep, Cards};
use crate::card::{Card, Kind, Spell, Trap};
use crate::duel::Duel;
use crate::effect::{Effect, Use, EFFECT};
use crate::rules::{used, Act, Group, Rules, NOTHING};

pub const CARDS: Cards = &[
    (
        "Jinzo",
        Rules {
            negates: Some(|duel, from, card, _| duel.works(from) && is_trap(duel, card)),
            forbids: Some(|duel, _, act| matches!(act, Act::Use(card) if is_trap(duel, card))),
            ..NOTHING
        },
    ),
    // traps can still be used, but do nothing
    (
        "Sorcerer of Dark Magic",
        Rules { negates: Some(|duel, _, card, _| is_trap(duel, card) && !duel.is_negated_today(Group::LastingTraps)), ..NOTHING },
    ),
    (
        "Harpie Lady 2",
        Rules {
            negates: Some(|duel, _, card, spot| spot.monster_zone().is_some() && is_flip_monster(duel, card.id) && !are_traps_off(duel)),
            forbids: Some(|duel, _, act| match act {
                Act::Use(card) => is_flip_monster(duel, card.id),
                Act::Keep(card) => is_flip_monster(duel, card),
                _ => false,
            }),
            ..NOTHING
        },
    ),
    (
        "Imperial Order",
        Rules {
            negates: Some(|duel, _, card, spot| spot.monster_zone().is_none() && !is_trap(duel, card)),
            standby: upkeep::<700>(),
            ..used(EFFECT)
        },
    ),
    (
        "World Suppression",
        used(Effect {
            can_use: |duel, by| answers_kind(duel, by, Kind::Spell(Spell::Field)),
            run: |duel, _| duel.negate_today(Group::FieldSpells),
            ..EFFECT
        }),
    ),
    (
        "Mystic Probe",
        used(Effect {
            can_use: |duel, by| answers_kind(duel, by, Kind::Spell(Spell::Lasting)),
            run: |duel, _| duel.negate_today(Group::LastingSpells),
            ..EFFECT
        }),
    ),
    (
        "Metal Detector",
        used(Effect {
            can_use: |duel, by| answers_kind(duel, by, Kind::Trap(Trap::Lasting)),
            run: |duel, _| duel.negate_today(Group::LastingTraps),
            ..EFFECT
        }),
    ),
];

fn is_trap(duel: &Duel, card: Card) -> bool {
    matches!(duel.kind(card), Kind::Trap(_))
}

/// The original doesn't look any further then, and flip monsters that are out already go on working.
fn are_traps_off(duel: &Duel) -> bool {
    let turns_off = |spot| match duel.works(spot) {
        true => is_named(duel, spot, "Jinzo") || is_named(duel, spot, "Sorcerer of Dark Magic"),
        false => duel.is_face_up(spot) && is_named(duel, spot, "Sorcerer of Dark Magic"),
    };
    duel.is_negated_today(Group::LastingTraps) || duel.table().any(turns_off)
}

fn answers_kind(duel: &Duel, by: &Use, kind: Kind) -> bool {
    duel.answered(by).is_some_and(|link| duel.kind(link.by.card) == kind)
}
