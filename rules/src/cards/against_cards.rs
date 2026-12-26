use super::Cards;
use crate::card::Kind;
use crate::duel::{Duel, Side};
use crate::effect::{used, Cost, Effect, Targets, Use, EFFECT};
use crate::table::Spot;

pub const CARDS: Cards = &[
    (
        "Seven Tools of the Bandit",
        used(Effect {
            can_use: |duel, by| answers(duel, by, |kind| matches!(kind, Kind::Trap(_))),
            cost: Cost::Life(1000),
            run: |duel, by| duel.negate_and_destroy(by),
            ..EFFECT
        }),
    ),
    (
        "Magic Jammer",
        used(Effect {
            can_use: |duel, by| answers(duel, by, |kind| matches!(kind, Kind::Spell(_))),
            cost: Cost::Discard(1),
            run: |duel, by| duel.negate_and_destroy(by),
            ..EFFECT
        }),
    ),
    (
        "Fairy's Hand Mirror",
        used(Effect {
            can_use: |duel, by| answers(duel, by, |kind| matches!(kind, Kind::Spell(_))) && !other_targets(duel, by).is_empty(),
            target: Targets::Ask(|duel, by| duel.ask_target_of(by, other_targets(duel, by))),
            run: |duel, by| {
                if let (Some(_), Some(&target)) = (duel.target(by), by.targets.first()) {
                    duel.redirect(by, target);
                }
            },
            ..EFFECT
        }),
    ),
    (
        "Mystical Refpanel",
        used(Effect {
            can_use: |duel, by| duel.answered(by).is_some_and(|link| can_turn_around(duel, by, &link.by)),
            run: |duel, by| duel.turn_around(by),
            ..EFFECT
        }),
    ),
];

/// The other monsters that the opponent's spell or trap could have been used on.
pub fn other_targets(duel: &Duel, by: &Use) -> Vec<Spot> {
    let is_monster = |spot: &Spot| duel.monster(*spot).is_some();
    let is_card = |other: &&Use| other.user != by.user && !other.is_power && !duel.kind(other.card).is_monster();
    let card = duel.answered(by).map(|link| &link.by).filter(is_card);
    let card = card.filter(|card| matches!(duel.all_targets(card)[..], [target] if is_monster(&target)));
    card.map_or(Vec::new(), |card| duel.fitting(card).into_iter().filter(is_monster).collect())
}

/// Only with cards in hand against the cards that look at a hand, no matter whose they look at.
fn can_turn_around(duel: &Duel, by: &Use, spell: &Use) -> bool {
    const FOR_HANDS: [&str; 4] = ["The Inexperienced Spy", "Confiscation", "Delinquent Duo", "The Forceful Sentry"];
    let has_hand = |side: Side| !duel[side].hand.is_empty();
    let is_for_player = matches!(spell.effect.target, Targets::User | Targets::Opponent | Targets::Player);
    let name = duel.name(spell.card);
    matches!(duel.kind(spell.card), Kind::Spell(_))
        && is_for_player
        && (!FOR_HANDS.contains(&name) || has_hand(by.user))
        && (name != "The Cheerful Coffin" || has_hand(by.user.other()))
}

/// Whether it answers such a card on the table. What a card does from the graveyard can't be stopped, and neither can one
/// that was out before.
fn answers(duel: &Duel, by: &Use, fits: fn(Kind) -> bool) -> bool {
    duel.answered(by).is_some_and(|link| link.by.spot.is_some() && !link.by.is_power && fits(duel.kind(link.by.card)))
}
