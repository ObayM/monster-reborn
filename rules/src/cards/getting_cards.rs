use super::names::has_effect;
use super::Cards;
use crate::card::{Card, Kind};
use crate::duel::{Duel, Event};
use crate::effect::{on_flip, used, Effect, On, Rules, Settling, Target, Targets, Use, EFFECT, NOTHING};

pub const CARDS: Cards = &[
    (
        "Pot of Greed",
        used(Effect { can_use: |duel, by| duel[by.user].deck.len() >= 2, run: |duel, by| duel.draw_cards(by.user, 2), ..EFFECT }),
    ),
    (
        "Jar of Greed",
        used(Effect { can_use: |duel, by| !duel[by.user].deck.is_empty(), run: |duel, by| duel.draw_cards(by.user, 1), ..EFFECT }),
    ),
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
            run: |duel, by| {
                duel.draw_cards(by.user, 3);
                duel.ask_discard(by.user, by, 2, |_, _| {});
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
        "Backup Soldier",
        used(Effect {
            can_use: |duel, by| {
                let monsters = duel[by.user].graveyard.iter().filter(|&&card| duel.kind(card).is_monster()).count();
                monsters >= 5 && !weak_and_plain(duel, by).is_empty()
            },
            target: Targets::Ask(|duel, by| {
                duel.ask_cards(by.user, by, weak_and_plain(duel, by), 3, true, |duel, _, picked| {
                    duel.using().targets = picked.into_iter().map(Target::from).collect();
                });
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
