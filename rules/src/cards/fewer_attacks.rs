use super::Cards;
use crate::card::Race;
use crate::duel::Duel;
use crate::effect::{used, Act, Duty, Rules, EFFECT};
use crate::table::Spot;

/// Cards that keep monsters from attacking, or make it harder.
pub const CARDS: Cards = &[
    (
        "Insect Barrier",
        Rules {
            forbids: Some(|duel, from, act| {
                matches!(act, Act::DeclareAttack(spot) if spot.side != from.side && duel.race(spot) == Race::Insect)
            }),
            ..used(EFFECT)
        },
    ),
    (
        "The Dark Door",
        Rules {
            toll: Some(|duel, from, attacker| {
                let card = duel.card_at(attacker);
                if let Some(state) = duel.state_mut(from) {
                    state.noted = card;
                }
            }),
            forbids: Some(|duel, from, act| {
                let first = duel.state(from).and_then(|state| state.noted);
                matches!(act, Act::Attack(spot) if first.is_some() && first != duel.card_at(spot))
            }),
            battle_end: Some(Duty {
                order: 7,
                in_graveyard: false,
                run: |duel, by| {
                    if let Some(state) = duel.own_state(by) {
                        state.noted = None;
                    }
                },
            }),
            ..used(EFFECT)
        },
    ),
    (
        "Gravekeeper's Servant",
        Rules {
            toll: Some(|duel, from, attacker| {
                if attacker.side != from.side {
                    duel.discard_from_deck(attacker.side, 1);
                }
            }),
            forbids: Some(|duel, from, act| {
                let is_short = |side| duel[side].deck.len() < same_at_work(duel, from);
                matches!(act, Act::DeclareAttack(spot) if spot.side != from.side && is_short(spot.side))
            }),
            ..used(EFFECT)
        },
    ),
];

/// How many of this card work on its player's side.
fn same_at_work(duel: &Duel, from: Spot) -> usize {
    let id = duel.card_at(from).map(|card| card.id);
    duel.working().filter(|&spot| spot.side == from.side && duel.card_at(spot).map(|card| card.id) == id).count()
}
