//! Monsters that get at the fusion pile, and one that gets materials back.
use super::Cards;
use crate::card::Card;
use crate::duel::{Duel, Position, Side};
use crate::effect::{Cost, Effect, EFFECT};
use crate::rules::{on_flip, Act, Rules, NOTHING};
use crate::worth::Change;

pub const CARDS: Cards = &[
    (
        "Cyber-Stein",
        Rules {
            power: Some(Effect {
                can_use: |duel, by| !duel[by.user].fusions.is_empty() && duel.can_special_summon(by.user),
                cost: Cost::Life(5000),
                run: |duel, by| {
                    if duel.can_special_summon(by.user) {
                        duel.ask_card(by.user, by, pile(duel, by.user), |duel, by, card| {
                            duel.special_summon(by.user, card, Position::Attack);
                        });
                    }
                },
                ..EFFECT
            }),
            ..NOTHING
        },
    ),
    (
        "Gale Dogra",
        Rules {
            power: Some(Effect {
                can_use: |duel, by| !duel[by.user].fusions.is_empty(),
                cost: Cost::Life(3000),
                run: |duel, by| {
                    duel.ask_card(by.user, by, pile(duel, by.user), |duel, by, picked| {
                        // the first copy of it goes, whichever was picked
                        let first = duel[by.user].fusions.iter().copied().find(|card| card.id == picked.id);
                        first.into_iter().for_each(|card| duel.hand_to_graveyard(card));
                    });
                },
                ..EFFECT
            }),
            ..NOTHING
        },
    ),
    (
        "Summoner of Illusions",
        on_flip(Effect {
            can_use: |duel, by| !duel[by.user].fusions.is_empty() && duel.allows(Act::SpecialSummon(by.user)),
            cost: Cost::Tribute(1, |_, by, spot| by.spot != Some(spot)),
            run: |duel, by| {
                if !duel.can_special_summon(by.user) {
                    return;
                }
                duel.ask_card(by.user, by, pile(duel, by.user), |duel, by, card| {
                    duel.ask_position(by.user, by, card, Position::Defense, move |duel, by, position| {
                        duel.special_summon(by.user, card, position);
                        if let Some(spot) = duel.where_is(card) {
                            duel.mark_and_doom(by, spot, Change::Nothing);
                        }
                    });
                });
            },
            ..EFFECT
        }),
    ),
    (
        "Wroughtweiler",
        on_flip(Effect {
            can_use: |duel, by| materials_buried(duel, by.user).len() >= 2,
            run: |duel, by| {
                let cards = materials_buried(duel, by.user);
                if cards.len() >= 2 {
                    duel.ask_cards(by.user, by, cards, 2, false, |duel, _, picked| {
                        picked.into_iter().for_each(|card| duel.graveyard_to_hand(card));
                    });
                }
            },
            ..EFFECT
        }),
    ),
];

fn pile(duel: &Duel, side: Side) -> Vec<Card> {
    duel[side].fusions.clone()
}

/// What's in their graveyard that got there as fusion material.
fn materials_buried(duel: &Duel, side: Side) -> Vec<Card> {
    duel[side].graveyard.iter().copied().filter(|&card| duel.was_material(card)).collect()
}
