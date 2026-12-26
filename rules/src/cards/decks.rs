use crate::card::{Card, Kind};
use crate::duel::Duel;
use crate::effect::{on_flip, used, Effect, On, Rules, Targets, Use, EFFECT, NOTHING};
use super::Cards;
use super::destroying_spells::other_spell;
use super::names::same_name;

pub const CARDS: Cards = &[
    ("Needle Worm", on_flip(Effect { run: |duel, by| duel.discard_from_deck(by.user.other(), 5), ..EFFECT })),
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
    (
        "Yado Karu",
        Rules {
            on: &[(
                On::ToDefense,
                Effect { can_use: |duel, by| by.spot.is_some_and(|spot| duel.is_face_up(spot)), run: offer_to_put_under, ..EFFECT },
            )],
            ..NOTHING
        },
    ),
    ("Monster Recovery", used(Effect {
        can_use: |duel, by| duel[by.user].hand.iter().all(|&card| card.owner == by.user || card == by.card),
        target: Targets::OnTable(|duel, by, spot| duel.monster(spot).is_some_and(|monster| spot.side == by.user && monster.card.owner == by.user)),
        run: |duel, by| {
            if !duel.target(by).is_some_and(|spot| duel.return_to_deck(spot)) {
                return;
            }
            let count = duel[by.user].hand.len();
            let has_others = duel[by.user].hand.iter().any(|card| card.owner != by.user);
            (0..count).for_each(|_| duel.hand_to_deck_top(by.user, 0));
            duel.shuffle_deck(by.user);
            if has_others {
                duel.shuffle_deck(by.user.other());
            }
            duel.draw_cards(by.user, count);
        },
        ..EFFECT
    })),
    ("Nobleman of Crossout", used(Effect {
        target: Targets::OnTable(|duel, _, spot| duel.monster(spot).is_some() && !duel.is_face_up(spot)),
        run: |duel, by| remove_all_copies(duel, by, |duel, card| duel.rules(card).flip.is_some()),
        ..EFFECT
    })),
    ("Nobleman of Extermination", used(Effect {
        target: Targets::OnTable(|duel, by, spot| other_spell(duel, by, spot) && !duel.is_face_up(spot)),
        run: |duel, by| remove_all_copies(duel, by, |duel, card| matches!(duel.kind(card), Kind::Trap(_))),
        ..EFFECT
    })),
];

fn offer_to_put_under(duel: &mut Duel, by: &Use) {
    if duel[by.user].hand.is_empty() {
        return;
    }
    duel.ask_yes_or_no(by.user, by, |duel, by, yes| {
        if yes {
            duel.ask_hand(by.user, by, by.user, |duel, by, hand| {
                duel.hand_to_deck_bottom(by.user, hand);
                offer_to_put_under(duel, by);
            });
        }
    });
}

/// Turns the target up and removes it, and if it's one of those also every copy of it in both decks.
fn remove_all_copies(duel: &mut Duel, by: &Use, is_one: fn(&Duel, Card) -> bool) {
    let Some(target) = duel.target(by).filter(|&spot| !duel.is_face_up(spot)) else { return };
    let card = by.targets[0].card;
    duel.turn_up_as_it_lies(target);
    duel.remove_at(target);
    if !is_one(duel, card) {
        return;
    }
    let sides = [by.user, by.user.other()];
    for side in sides {
        let copies: Vec<Card> = duel[side].deck.iter().copied().filter(|&other| same_name(duel, card, other)).collect();
        copies.into_iter().for_each(|copy| duel.remove(copy));
    }
    for side in sides {
        duel.shuffle_deck(side);
    }
}
