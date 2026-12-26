//! What every card does, by its name. Cards that aren't in here do nothing.

mod against_attacks;
mod against_cards;
mod destroying;
mod equips;
mod fields;
mod getting_cards;
mod graveyard;
mod lasting;

use crate::effect::{Rules, NOTHING};

type Cards = &'static [(&'static str, Rules)];

const ALL: &[Cards] = &[
    against_attacks::CARDS,
    against_cards::CARDS,
    destroying::CARDS,
    equips::CARDS,
    fields::CARDS,
    getting_cards::CARDS,
    graveyard::CARDS,
    lasting::CARDS,
];

pub(crate) fn rules_of(name: &str) -> &'static Rules {
    let known = ALL.iter().flat_map(|cards| cards.iter()).find(|(card, _)| *card == name);
    known.map_or(&NOTHING, |(_, rules)| rules)
}
