use super::Cards;
use crate::card::{Card, Kind};
use crate::duel::{Duel, Side};
use crate::effect::{used, Cost, Effect, Rules, Use, EFFECT, NOTHING};

/// Monsters that were beaten in battle come back when the turn ends.
pub const CARDS: Cards = &[
    ("Lady Panther", gives_itself(Effect { run: |duel, by| duel.start_later(by, (13, 1), true, &TO_DECK_TOP), ..EFFECT })),
    ("Crimson Sentry", gives_itself(Effect { run: |duel, by| duel.start_later(by, (13, 2), true, &TO_DECK_BOTTOM), ..EFFECT })),
    ("Emperor Sem", gives_itself(Effect { run: |duel, by| duel.start_later(by, (13, 3), true, &SPELL_TO_DECK_BOTTOM), ..EFFECT })),
    ("The Forgiving Maiden", gives_itself(Effect { run: |duel, by| duel.start_later(by, (13, 4), true, &TO_HAND), ..EFFECT })),
    (
        "Monster Reincarnation",
        used(Effect {
            can_use: |duel, _| !duel.working().any(|spot| duel.rules_at(spot).is_some_and(|rules| rules.empties_graveyards)),
            cost: Cost::DiscardOne(|duel, card| duel.kind(card).is_monster()),
            run: |duel, by| duel.start_later(by, (12, 0), false, &TO_HAND),
            ..EFFECT
        }),
    ),
];

const TO_DECK_TOP: Effect =
    take_back(|duel, by| duel.ask_card(by.user, by, fallen(duel, by.user), |duel, _, card| duel.graveyard_to_deck_top(card)));
const TO_DECK_BOTTOM: Effect =
    take_back(|duel, by| duel.ask_card(by.user, by, fallen(duel, by.user), |duel, _, card| duel.graveyard_to_deck_bottom(card)));
const TO_HAND: Effect =
    take_back(|duel, by| duel.ask_card(by.user, by, fallen(duel, by.user), |duel, _, card| duel.graveyard_to_hand(card)));

const SPELL_TO_DECK_BOTTOM: Effect = Effect {
    can_use: |duel, by| !lost_spells(duel, by.user).is_empty(),
    run: |duel, by| duel.ask_card(by.user, by, lost_spells(duel, by.user), |duel, _, card| duel.graveyard_to_deck_bottom(card)),
    ..EFFECT
};

const fn take_back(run: fn(&mut Duel, &Use)) -> Effect {
    Effect { can_use: |duel, by| !fallen(duel, by.user).is_empty(), run, ..EFFECT }
}

/// The monster is its own price.
const fn gives_itself(effect: Effect) -> Rules {
    Rules {
        power: Some(Effect {
            can_use: |duel, by| by.spot.is_some_and(|spot| duel.can_tribute(spot)),
            cost: Cost::Other(|duel, by| by.spot.into_iter().for_each(|spot| duel.tribute(spot))),
            ..effect
        }),
        ..NOTHING
    }
}

fn fallen(duel: &Duel, side: Side) -> Vec<Card> {
    let player = &duel[side];
    player.graveyard.iter().copied().filter(|card| player.fallen.contains(card)).collect()
}

fn lost_spells(duel: &Duel, side: Side) -> Vec<Card> {
    let player = &duel[side];
    let is_lost = |card: &Card| player.lost.contains(card) && matches!(duel.kind(*card), Kind::Spell(_));
    player.graveyard.iter().copied().filter(is_lost).collect()
}
