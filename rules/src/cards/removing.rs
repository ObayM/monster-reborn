use super::Cards;
use crate::effect::{on_flip, Cost, Effect, Rules, EFFECT, NOTHING};

pub const CARDS: Cards = &[
    ("Dark Magician of Chaos", Rules { empties_graveyards: true, ..NOTHING }),
    (
        "Lady Assailant of Flames",
        on_flip(Effect {
            can_use: |duel, by| duel[by.user].deck.len() >= 3,
            cost: Cost::Other(|duel, by| duel.remove_from_deck(by.user, 3)),
            run: |duel, by| duel.damage(by.user.other(), 800),
            ..EFFECT
        }),
    ),
    (
        "Fire Sorcerer",
        on_flip(Effect {
            can_use: |duel, by| duel[by.user].hand.len() >= 2,
            cost: Cost::Other(|duel, by| {
                for _ in 0..2 {
                    if let Some(hand) = duel.random_in_hand(by.user) {
                        duel.remove(duel[by.user].hand[hand]);
                    }
                }
            }),
            run: |duel, by| duel.damage(by.user.other(), 800),
            ..EFFECT
        }),
    ),
];
