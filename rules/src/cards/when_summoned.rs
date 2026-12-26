//! Monsters that do something when a monster is summoned, mostly themselves.
use super::destroying::destroy_one;
use super::lasting::HOLDS_ONE;
use super::Cards;
use crate::card::Race;
use crate::duel::Event;
use crate::effect::{Effect, How, Targets, EFFECT};
use crate::fighting::{Fighting, PLAIN};
use crate::rules::{Act, On, Rules, NOTHING};
use crate::table::Spot;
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
    ("Blizzard Dragon", Rules { on: &[(On::NormalSummoned, HOLDS_ONE)], ..NOTHING }),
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
                    // it starts even with nobody to copy
                    target: Targets::Ask(|duel, by| {
                        let is_model =
                            |&spot: &Spot| spot.side != by.user && duel.is_face_up(spot) && duel.allows(Act::Target(spot, by.card));
                        duel.ask_target_of(by, duel.monsters().filter(is_model).collect());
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
            fighting: Fighting { also_from_defense: true, ..PLAIN },
            ..NOTHING
        },
    ),
    (
        "Jenis, Lightsworn Mender",
        Rules {
            watches: Some(|duel, own, event| {
                if matches!(event, Event::Summoned { spot, how: How::Normal | How::Flip, .. } if spot != own) {
                    duel.gain_life(own.side, 500);
                }
            }),
            ..NOTHING
        },
    ),
];
