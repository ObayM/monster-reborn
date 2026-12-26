use super::names::is_named;
use super::Cards;
use crate::card::Card;
use crate::duel::Duel;
use crate::effect::{Effect, Use, EFFECT};
use crate::leaving::Leaving;
use crate::rules::{used, Duty, Rules, NOTHING};
use crate::table::{Spot, Zone};

const PIECES: [&str; 5] = [
    "Right Leg of the Forbidden One",
    "Left Leg of the Forbidden One",
    "Right Arm of the Forbidden One",
    "Left Arm of the Forbidden One",
    "Exodia the Forbidden One",
];

/// In the order they're laid down.
const MESSAGES: [&str; 4] = [r#"Spirit Message "I""#, r#"Spirit Message "N""#, r#"Spirit Message "A""#, r#"Spirit Message "L""#];

const MESSAGE: Rules = Rules { is_unplayable: true, takes_along: Some(falls_with), ..NOTHING };

pub const CARDS: Cards = &[
    (
        PIECES[4],
        Rules {
            wins: Some(|duel, spot| {
                let in_hand = |piece: &&str| duel[spot.side].hand.iter().any(|&card| duel.name(card) == *piece);
                matches!(spot.zone, Zone::Hand(_)) && PIECES.iter().all(in_hand)
            }),
            ..NOTHING
        },
    ),
    (
        "Destiny Board",
        Rules {
            end: Some(Duty {
                order: 16,
                in_graveyard: false,
                run: |duel, by| {
                    let Some(spot) = by.spot.filter(|&spot| by.user != duel.active() && duel.works(spot)) else { return };
                    if duel.spell_room(by.user, by.card).is_some() {
                        duel.queue(Use { is_power: true, ..Use::new(by.card, by.user, Some(spot), &NEXT_MESSAGE) });
                    }
                },
            }),
            takes_along: Some(falls_with),
            wins: Some(|duel, spot| {
                let is_out = |message: &&str| {
                    duel.spells().any(|other| other.side == spot.side && duel.is_face_up(other) && is_named(duel, other, message))
                };
                MESSAGES.iter().all(is_out)
            }),
            ..used(EFFECT)
        },
    ),
    (MESSAGES[0], MESSAGE),
    (MESSAGES[1], MESSAGE),
    (MESSAGES[2], MESSAGE),
    (MESSAGES[3], MESSAGE),
];

const NEXT_MESSAGE: Effect = Effect {
    run: |duel, by| {
        let count = duel.own_state(by).map_or(MESSAGES.len(), |state| state.turns.into());
        let Some(wanted) = MESSAGES.get(count) else { return };
        let is_wanted = |card: &&Card| duel.name(**card) == *wanted;
        let in_deck = duel[by.user].deck.iter().find(is_wanted).copied();
        let Some(card) = in_deck.or_else(|| duel[by.user].hand.iter().find(is_wanted).copied()) else { return };
        if let Some(state) = duel.own_state(by) {
            state.turns += 1;
        }
        duel.lay_open(by.user, card);
        if in_deck.is_some() {
            duel.shuffle_deck(by.user);
        } else {
            duel.pay_for_stolen(by.user, card);
        }
    },
    ..EFFECT
};

/// The board and its messages go together.
fn falls_with(duel: &Duel, own: Spot, other: Spot, _: Leaving) -> bool {
    let is_part = |spot: Spot| duel.is_face_up(spot) && (is_board(duel, spot) || MESSAGES.iter().any(|name| is_named(duel, spot, name)));
    let was_working = |spot| duel.is_face_up(spot) && duel.state(spot).is_some_and(|state| !state.in_use && !state.negated);
    let has_board = duel.spells().any(|spot| spot.side == own.side && is_board(duel, spot) && was_working(spot));
    has_board && own.side == other.side && is_part(own) && is_part(other)
}

fn is_board(duel: &Duel, spot: Spot) -> bool {
    is_named(duel, spot, "Destiny Board")
}
