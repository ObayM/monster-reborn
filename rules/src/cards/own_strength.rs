use super::names::{is_named, same_name};
use super::Cards;
use crate::card::Race;
use crate::duel::{Duel, Position, Side};
use crate::effect::{used, Moment, Rules, EFFECT, NOTHING};
use crate::table::Spot;
use crate::worth::Change;

pub const CARDS: Cards = &[
    ("Machine King", itself(|duel, _| Change::Add(100 * with_race(duel, Race::Machine), 0))),
    ("Botanical Lion", itself(|duel, _| Change::Add(100 * with_race(duel, Race::Plant), 0))),
    ("Amazoness Tiger", itself(|duel, spot| Change::Add(500 * own(duel, spot.side, "Amazoness Paladin"), 0))),
    ("Amazoness Paladin", itself(|duel, spot| Change::Add(500 * own(duel, spot.side, "Amazoness Tiger"), 0))),
    (
        "Harpie's Pet Dragon",
        itself(|duel, _| {
            let harpies = [Side::A, Side::B].map(|side| own(duel, side, "Harpie Lady") + own(duel, side, "Cyber Harpie Lady"));
            let more = 300 * harpies.iter().sum::<i32>();
            Change::Add(more, more)
        }),
    ),
    (
        "Fairy King Truesdale",
        Rules {
            change: Some(|duel, from, spot| {
                let in_defense = duel.monster(from).is_some_and(|monster| monster.position == Position::Defense);
                if in_defense && spot.side == from.side && duel.race(spot) == Race::Plant {
                    Change::Add(500, 500)
                } else {
                    Change::Nothing
                }
            }),
            ..NOTHING
        },
    ),
    (
        "Aqua Chorus",
        Rules {
            change: Some(|duel, _, spot| {
                let Some(card) = duel.card_at(spot) else { return Change::Nothing };
                let is_twin = |other| {
                    other != spot && duel.is_face_up(other) && duel.card_at(other).is_some_and(|other| same_name(duel, other, card))
                };
                if duel.monsters().any(is_twin) {
                    Change::Add(500, 500)
                } else {
                    Change::Nothing
                }
            }),
            fits: |moment| matches!(moment, Moment::Met { .. }),
            ..used(EFFECT)
        },
    ),
];

/// A monster that's worth more or less than it says.
const fn itself(own_change: fn(&Duel, Spot) -> Change) -> Rules {
    Rules { own_change: Some(own_change), ..NOTHING }
}

fn with_race(duel: &Duel, race: Race) -> i32 {
    duel.monsters().filter(|&spot| duel.is_face_up(spot) && duel.race(spot) == race).count() as i32
}

/// How many cards with this name a player has face up.
fn own(duel: &Duel, side: Side, name: &str) -> i32 {
    let named = |&spot: &Spot| spot.side == side && duel.is_face_up(spot) && is_named(duel, spot, name);
    duel.monsters().filter(named).count() as i32
}
