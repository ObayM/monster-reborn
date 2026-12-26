use super::destroying_spells::other_spell;
use super::names::{is_flip_monster, same_name};
use super::Cards;
use crate::card::{Card, Kind, Race};
use crate::duel::{Duel, Position};
use crate::effect::{Cost, Effect, Targets, Use, EFFECT};
use crate::rules::{on_flip, used, On, Rules, NOTHING};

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
        "Parasite Paracide",
        Rules {
            flip: Some(Effect { can_use: |duel, by| duel.is_there(by), run: |duel, by| duel.plant(by), ..EFFECT }),
            on: &[(
                On::Drawn,
                Effect {
                    cost: Cost::Other(|duel, by| {
                        if duel[by.user].hand.contains(&by.card) {
                            duel[by.user].planted.retain(|&card| card != by.card);
                        }
                    }),
                    run: bite,
                    ..EFFECT
                },
            )],
            makes: Some(|duel, from, spot| (duel.state(from)?.put_on == Some(spot.side)).then_some(Race::Insect)),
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
        "Big Eye",
        on_flip(Effect {
            can_use: |duel, by| !duel[by.user].deck.is_empty(),
            run: |duel, by| {
                let top = duel[by.user].deck.iter().take(5).copied().collect();
                duel.ask_cards(by.user, by, top, 5, false, |duel, by, order| duel.put_on_deck(by.user, &order));
            },
            ..EFFECT
        }),
    ),
    (
        "Painful Choice",
        used(Effect {
            can_use: |duel, by| duel.in_deck(by.user).count() >= 5,
            run: |duel, by| {
                let deck: Vec<Card> = duel.in_deck(by.user).collect();
                if deck.len() >= 5 {
                    duel.ask_cards(by.user, by, deck, 5, false, |duel, by, picked| {
                        duel.put_on_deck(by.user, &picked);
                        duel.ask_card(by.user.other(), by, picked, |duel, by, card| {
                            duel.deck_to_hand(by.user, card);
                            duel.discard_from_deck(by.user, 4);
                            duel.shuffle_deck(by.user);
                        });
                    });
                }
            },
            ..EFFECT
        }),
    ),
    ("Thunder Dragon", Rules { from_hand: Some(Effect { run: |duel, by| take_copies(duel, by, 2), ..EFFECT }), ..NOTHING }),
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
    (
        "Monster Recovery",
        used(Effect {
            can_use: |duel, by| duel[by.user].hand.iter().all(|&card| card.owner == by.user || card == by.card),
            target: Targets::OnTable(|duel, by, spot| {
                duel.monster(spot).is_some_and(|monster| spot.side == by.user && monster.card.owner == by.user)
            }),
            run: |duel, by| {
                if !duel.reach_target(by).is_some_and(|spot| duel.return_to_deck(&[spot])) {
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
        }),
    ),
    (
        "Nobleman of Crossout",
        used(Effect {
            target: Targets::OnTable(|duel, _, spot| duel.monster(spot).is_some() && !duel.is_face_up(spot)),
            run: |duel, by| remove_all_copies(duel, by, |duel, card| is_flip_monster(duel, card.id)),
            ..EFFECT
        }),
    ),
    (
        "Nobleman of Extermination",
        used(Effect {
            target: Targets::OnTable(|duel, by, spot| other_spell(duel, by, spot) && !duel.is_face_up(spot)),
            run: |duel, by| remove_all_copies(duel, by, |duel, card| matches!(duel.kind(card), Kind::Trap(_))),
            ..EFFECT
        }),
    ),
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
    if !duel.target(by).is_some_and(|spot| !duel.is_face_up(spot)) {
        return;
    }
    let Some(target) = duel.reach_target(by) else { return };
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

/// The first one comes unasked.
fn take_copies(duel: &mut Duel, by: &Use, most: usize) {
    let copy = duel[by.user].deck.iter().copied().find(|card| card.id == by.card.id);
    if let Some(copy) = copy {
        duel.deck_to_hand(by.user, copy);
        if most > 1 && duel[by.user].deck.iter().any(|card| card.id == by.card.id) {
            return duel.ask_yes_or_no(by.user, by, move |duel, by, yes| {
                if yes {
                    take_copies(duel, by, most - 1);
                } else {
                    duel.shuffle_deck(by.user);
                }
            });
        }
    }
    duel.shuffle_deck(by.user);
}

/// It comes out for the player who drew it, or it's destroyed.
fn bite(duel: &mut Duel, by: &Use) {
    if !duel[by.user].hand.contains(&by.card) {
        return;
    }
    if !duel.can_special_summon(by.user) {
        return duel.throw_away(by.card);
    }
    duel.special_summon(by.user, by.card, Position::Defense);
    if let Some(state) = duel.where_is(by.card).and_then(|spot| duel.state_mut(spot)) {
        state.put_on = Some(by.user);
    }
    duel.damage(by.user, 1000);
}
