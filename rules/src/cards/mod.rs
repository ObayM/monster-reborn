//! What every card does, by its name. Cards that aren't in here do nothing.

mod against_attacks;
mod against_cards;
mod boosting;
mod control;
mod decks;
mod destroying;
mod destroying_spells;
mod discarding;
mod equips;
mod fields;
mod getting_cards;
mod graveyard;
mod lasting;
mod life;
mod names;
mod negating;
mod own_strength;
mod positions;
mod removing;
mod returning;
mod summoning;

use crate::duel::Duel;
use crate::effect::{Duty, Rules, Use, NOTHING};
use crate::fighting::Fighter;
use crate::worth::Change;

type Cards = &'static [(&'static str, Rules)];

const ALL: &[Cards] = &[
    against_attacks::CARDS,
    against_cards::CARDS,
    boosting::CARDS,
    control::CARDS,
    decks::CARDS,
    destroying::CARDS,
    destroying_spells::CARDS,
    discarding::CARDS,
    equips::CARDS,
    fields::CARDS,
    getting_cards::CARDS,
    graveyard::CARDS,
    lasting::CARDS,
    life::CARDS,
    negating::CARDS,
    own_strength::CARDS,
    positions::CARDS,
    removing::CARDS,
    returning::CARDS,
    summoning::CARDS,
];

pub(crate) fn rules_of(name: &str) -> &'static Rules {
    let known = ALL.iter().flat_map(|cards| cards.iter()).find(|(card, _)| *card == name);
    known.map_or(&NOTHING, |(_, rules)| rules)
}

/// Life points its player has to pay in each of their standby phases, or the card is destroyed.
const fn upkeep<const COST: u16>() -> Option<Duty> {
    Some(Duty { order: 100, in_graveyard: false, run: pay_or_lose::<COST> })
}

fn pay_or_lose<const COST: u16>(duel: &mut Duel, by: &Use) {
    let Some(spot) = by.spot.filter(|_| by.user == duel.active()) else { return };
    if duel[by.user].life <= COST {
        return duel.destroy(&[spot]);
    }
    duel.ask_yes_or_no(by.user, by, move |duel, by, yes| {
        if yes {
            duel.lose_life(by.user, COST);
        } else {
            duel.destroy(&[spot]);
        }
    });
}

/// The monster that beat this one stays weaker.
fn weaken_winner(duel: &mut Duel, me: &Fighter, other: &Fighter) {
    if me.is_beaten && !other.is_beaten {
        duel.mark_for_good(&me.as_use(), other.spot, Change::Add(-500, -500));
    }
}
