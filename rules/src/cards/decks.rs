use crate::effect::{on_flip, used, Effect, On, Rules, EFFECT, NOTHING};
use super::Cards;

pub const CARDS: Cards = &[
    (
        "Needle Worm",
        on_flip(Effect { run: |duel, by| duel.discard_from_deck(by.user.other(), 5), ..EFFECT }),
    ),
    (
        "Tainted Wisdom",
        Rules {
            on: &[(
                On::ToDefense,
                Effect {
                    can_use: |duel, by| by.spot.is_some_and(|spot| duel.is_face_up(spot)),
                    run: |duel, by| duel.shuffle_deck(by.user),
                    ..EFFECT
                },
            )],
            ..NOTHING
        },
    ),
    (
        "Winged Sage Falcos",
        Rules { on: &[(On::Buried, Effect { run: |duel, by| duel.graveyard_to_deck_top(by.card), ..EFFECT })], ..NOTHING },
    ),
    (
        "Wulf, Lightsworn Beast",
        Rules { on: &[(On::DiscardedFromDeck, Effect { run: |duel, by| duel.graveyard_into_deck(by.user), ..EFFECT })], ..NOTHING },
    ),
    ("Ancient Telescope", used(EFFECT)),
];
