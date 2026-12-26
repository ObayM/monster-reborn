use super::destroying::{destroy_all, destroy_one};
use super::Cards;
use crate::card::Kind;
use crate::duel::Duel;
use crate::effect::{on_flip, used, Effect, Targets, Use, EFFECT};
use crate::table::{Spot, Zone};

pub const CARDS: Cards = &[
    ("Mystical Space Typhoon", used(destroy_one(other_spell))),
    ("Heavy Storm", used(destroy_all(other_spell))),
    ("Harpie's Feather Duster", used(destroy_all(|duel, by, spot| spot.side != by.user && duel.spell(spot).is_some()))),
    ("Remove Trap", used(destroy_one(|duel, _, spot| duel.is_face_up(spot) && is_trap(duel, spot)))),
    ("Trap Master", on_flip(DESTROY_TRAP)),
    ("Toy Magician", on_flip(DESTROY_TRAP)),
    ("De-Spell", used(DESTROY_SPELL)),
    ("Brotherhood of the Fire Fist - Gorilla", on_flip(DESTROY_SPELL)),
    (
        "Tiger Dragon",
        on_flip(Effect {
            target: Targets::Each(&[is_set, is_set]),
            run: |duel, by| {
                let targets: Vec<Spot> = duel.all_targets(by).into_iter().filter(|&spot| is_set(duel, by, spot)).collect();
                duel.destroy(&targets);
            },
            ..EFFECT
        }),
    ),
];

/// These look at a face-down card, and it stays when it's something else.
const DESTROY_TRAP: Effect = Effect {
    run: |duel, by| destroy_target_if(duel, by, true),
    ..destroy_one(|duel, by, spot| spot.zone != Zone::Field && (is_set(duel, by, spot) || is_trap(duel, spot)))
};

const DESTROY_SPELL: Effect = Effect {
    run: |duel, by| destroy_target_if(duel, by, false),
    ..destroy_one(|duel, by, spot| other_spell(duel, by, spot) && (is_set(duel, by, spot) || !is_trap(duel, spot)))
};

fn destroy_target_if(duel: &mut Duel, by: &Use, trap: bool) {
    if let Some(target) = duel.target(by).filter(|&spot| is_trap(duel, spot) == trap) {
        duel.destroy(&[target]);
    }
}

pub fn other_spell(duel: &Duel, by: &Use, spot: Spot) -> bool {
    duel.spell(spot).is_some() && by.spot != Some(spot)
}

fn is_set(duel: &Duel, _: &Use, spot: Spot) -> bool {
    duel.spell(spot).is_some_and(|spell| !spell.face_up)
}

fn is_trap(duel: &Duel, spot: Spot) -> bool {
    duel.card_at(spot).is_some_and(|card| matches!(duel.kind(card), Kind::Trap(_)))
}
