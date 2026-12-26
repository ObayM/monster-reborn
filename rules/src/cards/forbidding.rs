use super::names::same_name;
use super::Cards;
use crate::card::{Card, Kind};
use crate::duel::{Duel, Side};
use crate::effect::{used, Act, Effect, Rules, Targets, Use, EFFECT};
use crate::table::Spot;

pub const CARDS: Cards = &[
    (
        "Anti-Spell Fragrance",
        Rules {
            forbids: Some(|duel, _, act| match act {
                Act::UseAtOnce => true,
                Act::DiscardAsCost(card) => matches!(duel.kind(card), Kind::Spell(_)),
                _ => false,
            }),
            ..used(EFFECT)
        },
    ),
    (
        "Ground Collapse",
        Rules {
            forbids: Some(|duel, from, act| {
                let state = duel.state(from).filter(|state| state.is_spent);
                matches!(act, Act::UseZone(zone) if state.is_some_and(|state| state.zones.contains(&Some(zone))))
            }),
            ..used(Effect {
                can_use: |duel, _| all_free_zones(duel).len() >= 2,
                target: Targets::Ask(|duel, by| pick_zone(duel, by, 0)),
                run: |duel, by| {
                    let free = all_free_zones(duel);
                    if let Some(state) = duel.own_state(by) {
                        state.zones = state.zones.map(|zone| zone.filter(|zone| free.contains(zone)));
                        state.is_spent = true;
                    }
                },
                ..EFFECT
            })
        },
    ),
    (
        "Prohibition",
        Rules {
            negates: Some(|duel, from, spot| duel.card_at(spot).is_some_and(|card| is_prohibited(duel, from, card))),
            forbids: Some(|duel, from, act| {
                let is_named = |card: Card, exceptions: &[&str]| is_prohibited(duel, from, card) && !exceptions.contains(&duel.name(card));
                match act {
                    Act::Use(card) => is_named(card, &["Zoa", "Red-Eyes B. Dragon"]),
                    Act::Play(card) => is_named(card, &[]),
                    Act::SummonItself(card) => is_named(card, &["La Jinn the Mystical Genie of the Lamp"]),
                    Act::Attack(spot) | Act::ChangePosition(spot) => duel.card_at(spot).is_some_and(|card| is_named(card, &[])),
                    _ => false,
                }
            }),
            works_again: Some(spare_namesakes),
            ..used(Effect {
                target: Targets::Ask(|duel, by| {
                    duel.ask_any_card(by.user, by, |duel, by, id| {
                        if let Some(state) = duel.own_state(by) {
                            state.named = Some(id);
                        }
                    });
                }),
                run: |duel, by| {
                    if let Some(spot) = by.spot.filter(|_| duel.is_there(by)) {
                        spare_namesakes(duel, spot);
                    }
                },
                ..EFFECT
            })
        },
    ),
];

fn all_free_zones(duel: &Duel) -> Vec<Spot> {
    let zones = |side| duel.free_zones(side).map(move |zone| Spot::monster(side, zone));
    zones(Side::A).chain(zones(Side::B)).collect()
}

fn pick_zone(duel: &mut Duel, by: &Use, picked: usize) {
    let is_new = |zone: &Spot| by.spot.and_then(|own| duel.state(own)).is_some_and(|state| !state.zones.contains(&Some(*zone)));
    let zones = all_free_zones(duel).into_iter().filter(is_new).collect();
    duel.ask_spot(by.user, by, zones, move |duel, by, zone| {
        if let Some(state) = duel.own_state(by) {
            state.zones[picked] = Some(zone);
        }
        if picked == 0 {
            pick_zone(duel, by, 1);
        }
    });
}

fn is_prohibited(duel: &Duel, from: Spot, card: Card) -> bool {
    let named = duel.state(from).and_then(|state| state.named);
    named.is_some_and(|named| same_name(duel, card, Card { id: named, ..card })) && !duel.is_spared(from, card)
}

/// Cards that are out already when it begins to work aren't prohibited.
fn spare_namesakes(duel: &mut Duel, from: Spot) {
    duel.spare(from, Vec::new());
    let cards = duel.table().filter_map(|spot| duel.card_at(spot)).filter(|&card| is_prohibited(duel, from, card)).collect();
    duel.spare(from, cards);
}
