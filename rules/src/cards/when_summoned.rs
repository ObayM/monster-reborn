//! Monsters that do something when a monster is summoned, mostly themselves.
use super::destroying::destroy_one;
use super::Cards;
use crate::card::Race;
use crate::duel::Event;
use crate::effect::{Effect, How, On, Rules, Targets, EFFECT, NOTHING};
use crate::worth::Change;

pub const CARDS: Cards = &[
    (
        "Berfomet",
        Rules {
            on: &[(
                On::NormalSummoned,
                Effect {
                    run: |duel, by| {
                        let Some(&gazelle) =
                            duel[by.user].deck.iter().find(|&&card| duel.name(card) == "Gazelle the King of Mythical Beasts")
                        else {
                            return;
                        };
                        duel.ask_yes_or_no(by.user, by, move |duel, by, yes| {
                            if yes {
                                duel.deck_to_hand(by.user, gazelle);
                                duel.shuffle_deck(by.user);
                            }
                        });
                    },
                    ..EFFECT
                },
            )],
            ..NOTHING
        },
    ),
    (
        "Dark Magician Knight",
        Rules {
            on: &[(On::NormalSummoned, destroy_one(|duel, _, spot| duel.is_face_up(spot) && duel.race(spot) == Race::Dragon))],
            ..NOTHING
        },
    ),
    (
        "Copycat",
        Rules {
            on: &[(
                On::Summoned,
                Effect {
                    target: Targets::OnTable(|duel, by, spot| {
                        spot.side != by.user && duel.monster(spot).is_some() && duel.is_face_up(spot)
                    }),
                    run: |duel, by| {
                        if let (Some(own), true) = (by.spot, duel.target(by).is_some_and(|target| duel.is_face_up(target))) {
                            let original = duel.printed(by.targets[0].card);
                            duel.mark_for_good(by, own, Change::Base(original.attack as i32, original.defense as i32));
                        }
                    },
                    ..EFFECT
                },
            )],
            ..NOTHING
        },
    ),
    (
        "Total Defense Shogun",
        Rules {
            watches: Some(|duel, own, event| {
                if matches!(event, Event::Summoned { spot, how: How::Normal | How::Flip, .. } if spot == own) {
                    duel.change_position(own);
                }
            }),
            ..NOTHING
        },
    ),
    (
        "Jenis, Lightsworn Mender",
        Rules {
            watches: Some(|duel, own, event| {
                let spot = match event {
                    Event::Summoned { spot, how: How::Normal | How::Flip, .. } => spot,
                    Event::Set { spot, .. } if duel.monster(spot).is_some_and(|monster| !monster.was_special_summoned) => spot,
                    _ => return,
                };
                if spot != own {
                    duel.gain_life(own.side, 500);
                }
            }),
            ..NOTHING
        },
    ),
];
