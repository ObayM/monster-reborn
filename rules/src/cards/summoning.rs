//! Monsters that bring others out of the deck.
use super::after_fights::{does, starts};
use super::Cards;
use crate::card::{Attribute, Card, Stats};
use crate::duel::{Duel, Position, ZONES};
use crate::effect::{Effect, Use, EFFECT};
use crate::rules::{on_flip, Act, On};

pub const CARDS: Cards = &[
    ("Mystic Tomato", starts(&[(On::BeatenInBattle, recruit(|duel, by| summon_weak(duel, by, Attribute::Dark)))])),
    ("Giant Rat", starts(&[(On::BeatenInBattle, recruit(|duel, by| summon_weak(duel, by, Attribute::Earth)))])),
    ("Mother Grizzly", starts(&[(On::BeatenInBattle, recruit(|duel, by| summon_weak(duel, by, Attribute::Water)))])),
    ("UFO Turtle", starts(&[(On::BeatenInBattle, recruit(|duel, by| summon_weak(duel, by, Attribute::Fire)))])),
    ("Flying Kamakiri #1", starts(&[(On::BeatenInBattle, recruit(|duel, by| summon_weak(duel, by, Attribute::Wind)))])),
    ("Shining Angel", starts(&[(On::BeatenInBattle, recruit(|duel, by| summon_weak(duel, by, Attribute::Light)))])),
    (
        "Giant Germ",
        starts(&[(
            On::BeatenInBattle,
            does(|duel, by| {
                duel.damage(by.user.other(), 500);
                summon_copies(duel, by, Position::Attack, ZONES);
            }),
        )]),
    ),
    (
        "Nimble Momonga",
        starts(&[(
            On::BeatenInBattle,
            does(|duel, by| {
                duel.gain_life(by.user, 1000);
                summon_copies(duel, by, Position::Set, ZONES);
            }),
        )]),
    ),
    ("Gravekeeper's Spy", on_flip(does(|duel, by| summon_copies(duel, by, Position::Set, 1)))),
];

/// Summoning a monster from the deck.
const fn recruit(run: fn(&mut Duel, &Use)) -> Effect {
    Effect { can_use: |duel, by| duel.allows(Act::SpecialSummon(by.user)), run, ..EFFECT }
}

fn summon_weak(duel: &mut Duel, by: &Use, attribute: Attribute) {
    duel.summon_from_deck(by, move |stats: Stats| stats.attribute == attribute && stats.attack <= 1500);
}

/// Lets its player summon up to so many of the same card from the deck.
fn summon_copies(duel: &mut Duel, by: &Use, position: Position, most: usize) {
    if duel.can_special_summon(by.user) && copy_in_deck(duel, by).is_some() {
        duel.all_at_once();
        offer_copy(duel, by, position, most, false);
    }
}

fn offer_copy(duel: &mut Duel, by: &Use, position: Position, left: usize, came_out: bool) {
    let copy = copy_in_deck(duel, by).filter(|_| left > 0 && duel.free_zone(by.user).is_some());
    let stop = move |duel: &mut Duel, by: &Use| {
        if came_out {
            duel.shuffle_deck(by.user);
        }
    };
    let Some(copy) = copy else { return stop(duel, by) };
    duel.ask_yes_or_no(by.user, by, move |duel, by, yes| {
        if yes {
            duel.special_summon(by.user, copy, position);
            offer_copy(duel, by, position, left - 1, true);
        } else {
            stop(duel, by);
        }
    });
}

fn copy_in_deck(duel: &Duel, by: &Use) -> Option<Card> {
    duel[by.user].deck.iter().copied().find(|card| card.id == by.card.id)
}
