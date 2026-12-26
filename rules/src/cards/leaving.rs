use super::destroying::destroy_one;
use super::destroying_spells::other_spell;
use super::Cards;
use crate::card::{Card, Kind};
use crate::duel::Duel;
use crate::effect::{Effect, Moment, Use};
use crate::rules::{used, Rules};
use crate::table::Zone;

pub const CARDS: Cards = &[
    ("Gust", when_lost(|duel, by| lost_spell(by).is_some_and(|card| !matches!(duel.kind(card), Kind::Trap(_))))),
    ("Driving Snow", when_lost(|duel, by| lost_spell(by).is_some_and(|card| matches!(duel.kind(card), Kind::Trap(_))))),
    (
        "Michizure",
        Rules {
            fits: |moment| matches!(moment, Moment::LeftTable { .. } | Moment::DestroyedInBattle { .. }),
            ..used(Effect { can_use: lost_monster, ..destroy_one(|duel, _, spot| duel.monster(spot).is_some()) })
        },
    ),
];

const fn when_lost(can_use: fn(&Duel, &Use) -> bool) -> Rules {
    Rules { fits: |moment| matches!(moment, Moment::LeftTable { .. }), ..used(Effect { can_use, ..destroy_one(other_spell) }) }
}

/// The spell or trap the opponent just got to the graveyard.
fn lost_spell(by: &Use) -> Option<Card> {
    match by.moment? {
        Moment::LeftTable { card, from, by: other, is_buried: true } if from.side == by.user && other != by.user => {
            (!matches!(from.zone, Zone::Monster(_))).then_some(card)
        }
        _ => None,
    }
}

fn lost_monster(duel: &Duel, by: &Use) -> bool {
    let lost = match by.moment {
        Some(Moment::LeftTable { card, from, is_buried: true, .. }) if matches!(from.zone, Zone::Monster(_)) => card,
        Some(Moment::DestroyedInBattle { card, .. }) if duel.is_in_graveyard(card) => card,
        _ => return false,
    };
    lost.owner == by.user && duel.kind(lost).is_monster()
}
