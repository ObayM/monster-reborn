use super::Cards;
use crate::card::{Attribute, Stats};
use crate::duel::Duel;
use crate::effect::{Act, Effect, On, Rules, Use, EFFECT, NOTHING};

pub const CARDS: Cards = &[
    ("Mystic Tomato", Rules { on: &[(On::BeatenInBattle, recruit(|duel, by| summon_weak(duel, by, Attribute::Dark)))], ..NOTHING }),
    ("Giant Rat", Rules { on: &[(On::BeatenInBattle, recruit(|duel, by| summon_weak(duel, by, Attribute::Earth)))], ..NOTHING }),
];

/// Summoning a monster from the deck.
const fn recruit(run: fn(&mut Duel, &Use)) -> Effect {
    Effect { can_use: |duel, by| duel.allows(Act::SpecialSummon(by.user)), run, ..EFFECT }
}

fn summon_weak(duel: &mut Duel, by: &Use, attribute: Attribute) {
    duel.summon_from_deck(by, move |stats: Stats| stats.attribute == attribute && stats.attack <= 1500);
}
