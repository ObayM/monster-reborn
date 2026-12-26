use super::discarding::opponent_has_hand;
use super::Cards;
use crate::duel::Side;
use crate::effect::{Effect, Targets, EFFECT};
use crate::rules::{used, Rules};

pub const CARDS: Cards = &[
    (
        "Exchange",
        used(Effect {
            can_use: |duel, by| opponent_has_hand(duel, by) && duel.hand_besides(by) > 0,
            run: |duel, by| {
                duel.ask_hand(by.user, by, by.user.other(), |duel, by, theirs| {
                    duel.ask_hand(by.user.other(), by, by.user, move |duel, by, own| {
                        duel.swap_in_hands(if by.user == Side::A { [own, theirs] } else { [theirs, own] });
                    });
                });
            },
            ..EFFECT
        }),
    ),
    (
        "The Forceful Sentry",
        used(Effect {
            can_use: opponent_has_hand,
            target: Targets::Opponent,
            run: |duel, by| {
                duel.ask_hand(by.user, by, by.player, |duel, by, hand| {
                    let owner = duel[by.player].hand[hand].owner;
                    duel.hand_to_deck_top(by.player, hand);
                    duel.shuffle_deck(owner);
                });
            },
            ..EFFECT
        }),
    ),
    (
        "The Inexperienced Spy",
        used(Effect {
            can_use: opponent_has_hand,
            target: Targets::Opponent,
            run: |duel, by| {
                if by.player != by.user {
                    duel.ask_hand(by.user, by, by.player, |_, _, _| {});
                }
            },
            ..EFFECT
        }),
    ),
    ("Infinite Cards", Rules { no_hand_limit: true, ..used(EFFECT) }),
    ("Respect Play", Rules { shows_hand: Some(|duel, _, side| side == duel.active()), ..used(EFFECT) }),
    ("Ceremonial Bell", Rules { shows_hand: Some(|_, _, _| true), ..used(EFFECT) }),
];
