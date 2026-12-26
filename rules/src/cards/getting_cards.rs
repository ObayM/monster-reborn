use super::Cards;
use crate::card::Kind;
use crate::effect::{used, Effect, On, Rules, Targets, EFFECT, NOTHING};

pub const CARDS: Cards = &[
    (
        "Pot of Greed",
        used(Effect { can_use: |duel, by| duel[by.user].deck.len() >= 2, run: |duel, by| duel.draw_cards(by.user, 2), ..EFFECT }),
    ),
    (
        "Sangan",
        Rules {
            on: &[(On::LeftTable, Effect { run: |duel, by| duel.search_deck(by, |stats| stats.attack <= 1500), ..EFFECT })],
            ..NOTHING
        },
    ),
    (
        "Magician of Faith",
        Rules {
            on: &[(
                On::Flip,
                Effect {
                    target: Targets::InGraveyard(|duel, by, card| card.owner == by.user && matches!(duel.kind(card), Kind::Spell(_))),
                    run: |duel, by| {
                        if let Some(target) = by.targets.first() {
                            duel.graveyard_to_hand(target.card);
                        }
                    },
                    ..EFFECT
                },
            )],
            ..NOTHING
        },
    ),
];
