use super::names::{counts_as, has_effect};
use super::Cards;
use crate::card::{Card, Kind};
use crate::duel::{Duel, Event, Player, Position};
use crate::effect::{Effect, Targets, Use, EFFECT};
use crate::rules::{on_flip, used, Act, On, Rules, Settling, SpecialOnly, NOTHING};
use crate::table::Spot;

pub const CARDS: Cards = &[
    (
        "Pot of Greed",
        used(Effect {
            can_use: |duel, by| duel[by.user].deck.len() >= 2,
            target: Targets::User,
            run: |duel, by| duel.draw_cards(by.player, 2),
            ..EFFECT
        }),
    ),
    (
        "Jar of Greed",
        used(Effect { can_use: |duel, by| !duel[by.user].deck.is_empty(), run: |duel, by| duel.draw_cards(by.user, 1), ..EFFECT }),
    ),
    ("Dark Sage", Rules { special_only: Some(SpecialOnly::ByItself), ..NOTHING }),
    ("Skelengel", on_flip(Effect { run: |duel, by| duel.draw_cards(by.user, 1), ..EFFECT })),
    (
        "Upstart Goblin",
        used(Effect {
            can_use: |duel, by| !duel[by.user].deck.is_empty(),
            run: |duel, by| {
                duel.draw_cards(by.user, 1);
                duel.gain_life(by.user.other(), 1000);
            },
            ..EFFECT
        }),
    ),
    (
        "Graceful Charity",
        used(Effect {
            can_use: |duel, by| duel[by.user].deck.len() >= 3,
            target: Targets::User,
            run: |duel, by| {
                duel.draw_cards(by.player, 3);
                let own = &duel[by.player];
                let planted = own.hand.iter().filter(|card| own.planted.contains(card)).count();
                duel.ask_discard(by.player, by, 3 - planted.clamp(1, 3), |_, _| {});
            },
            ..EFFECT
        }),
    ),
    (
        "Solemn Wishes",
        Rules {
            watches: Some(|duel, from, event| {
                if matches!(event, Event::Drew { side, .. } if side == from.side) {
                    duel.count(from, from.side);
                }
            }),
            settles: Some(Settling {
                order: 1,
                run: |duel, by| {
                    let has_drawn = duel.take_count(by).is_some();
                    if has_drawn {
                        duel.gain_life(by.user, 500);
                    }
                    has_drawn
                },
            }),
            ..used(EFFECT)
        },
    ),
    (
        "Sangan",
        Rules {
            on: &[(On::LeftTable, Effect { run: |duel, by| duel.search_deck(by, |stats| stats.attack <= 1500), ..EFFECT })],
            ..NOTHING
        },
    ),
    (
        "Witch of the Black Forest",
        Rules {
            on: &[(On::LeftTable, Effect { run: |duel, by| duel.search_deck(by, |stats| stats.defense <= 1500), ..EFFECT })],
            ..NOTHING
        },
    ),
    (
        "Magician of Faith",
        on_flip(Effect {
            target: Targets::InGraveyard(|duel, by, card| card.owner == by.user && matches!(duel.kind(card), Kind::Spell(_))),
            run: take_back_target,
            ..EFFECT
        }),
    ),
    (
        "Mask of Darkness",
        on_flip(Effect {
            target: Targets::InGraveyard(|duel, by, card| card.owner == by.user && matches!(duel.kind(card), Kind::Trap(_))),
            run: take_back_target,
            ..EFFECT
        }),
    ),
    (
        "Graverobber",
        used(Effect {
            target: Targets::InGraveyard(|duel, by, card| card.owner != by.user && matches!(duel.kind(card), Kind::Spell(_))),
            run: |duel, by| {
                if let Some(target) = by.targets.first() {
                    duel.steal_from_graveyard(by.user, target.card);
                }
            },
            ..EFFECT
        }),
    ),
    (
        "Backup Soldier",
        used(Effect {
            can_use: |duel, by| {
                let monsters = duel[by.user].graveyard.iter().filter(|&&card| duel.kind(card).is_monster()).count();
                monsters >= 5 && !weak_and_plain(duel, by).is_empty()
            },
            target: Targets::Ask(|duel, by| {
                duel.ask_cards(by.user, by, weak_and_plain(duel, by), 3, true, |duel, _, picked| duel.target_cards(picked));
            }),
            run: |duel, by| by.targets.iter().rev().for_each(|target| duel.graveyard_to_hand(target.card)),
            ..EFFECT
        }),
    ),
];

fn weak_and_plain(duel: &Duel, by: &Use) -> Vec<Card> {
    let fits = |card: &Card| duel.kind(*card).is_monster() && duel.printed(*card).attack <= 1500 && !has_effect(duel, *card);
    duel[by.user].graveyard.iter().copied().filter(fits).collect()
}

fn take_back_target(duel: &mut Duel, by: &Use) {
    if let Some(target) = by.targets.first() {
        duel.graveyard_to_hand(target.card);
    }
}

/// A Dark Magician that lived through a won coin toss can make way for a Dark Sage, who gets a spell from the deck.
pub fn call_dark_sage(duel: &mut Duel, by: &Use) {
    let has_room = duel.free_zone(by.user).is_some() && duel.allows(Act::SpecialSummon(by.user));
    let has_magician = own_dark_magicians(duel, by).into_iter().any(|spot| duel.works(spot));
    if !has_room || !has_magician || dark_sages(duel, by).is_empty() {
        return;
    }
    duel.ask_yes_or_no(by.user, by, |duel, by, yes| {
        if yes {
            duel.ask_spot(by.user, by, own_dark_magicians(duel, by), |duel, by, spot| {
                duel.tribute(spot);
                duel.ask_card(by.user, by, dark_sages(duel, by), summon_dark_sage);
            });
        }
    });
}

fn summon_dark_sage(duel: &mut Duel, by: &Use, sage: Card) {
    duel.ask_position(by.user, by, sage, Position::Defense, move |duel, by, position| {
        duel.special_summon(by.user, sage, position);
        let spells = duel[by.user].deck.iter().copied().filter(|&card| matches!(duel.kind(card), Kind::Spell(_))).collect();
        duel.ask_card(by.user, by, spells, |duel, by, card| {
            duel.deck_to_hand(by.user, card);
            duel.shuffle_deck(by.user);
        });
    });
}

fn dark_sages(duel: &Duel, by: &Use) -> Vec<Card> {
    let Player { hand, deck, .. } = &duel[by.user];
    hand.iter().chain(deck).copied().filter(|&card| duel.name(card) == "Dark Sage").collect()
}

fn own_dark_magicians(duel: &Duel, by: &Use) -> Vec<Spot> {
    let is_one = |&spot: &Spot| spot.side == by.user && duel.can_tribute(spot) && counts_as(duel, spot, "Dark Magician");
    duel.monsters().filter(is_one).collect()
}
