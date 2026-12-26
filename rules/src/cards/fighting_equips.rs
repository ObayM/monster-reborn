//! Equips that change how their monster fights.
use super::equips::{anyone, equip};
use super::names::is_named;
use super::Cards;
use crate::card::Race;
use crate::effect::Moment;
use crate::fighting::{Fighting, PLAIN};
use crate::rules::Rules;
use crate::worth::Change;

pub const CARDS: Cards = &[
    ("Fairy Meteor Crush", Rules { fighting: Fighting { pierces: true, ..PLAIN }, ..equip(anyone, |_, _, _| Change::Nothing) }),
    (
        "Cyclon Laser",
        Rules {
            fighting: Fighting { pierces: true, ..PLAIN },
            ..equip(|duel, _, spot| is_named(duel, spot, "Gradius"), |_, _, _| Change::Add(300, 0))
        },
    ),
    (
        "Sword of Dragon's Soul",
        Rules {
            fighting: Fighting {
                result: |duel, me, other| {
                    if duel.race(other.spot) == Race::Dragon {
                        duel.doom_after_battle(&me.as_use(), other.spot);
                    }
                },
                ..PLAIN
            },
            ..equip(|duel, _, spot| duel.race(spot) == Race::Warrior, |_, _, _| Change::Add(700, 0))
        },
    ),
    (
        "Metalmorph",
        Rules {
            stays: true,
            fits: |moment| matches!(moment, Moment::Met { .. }),
            fighting: Fighting {
                against: |_, me, other| if me.is_attacker { Change::AddLast(other.attack.div_ceil(2) as i32) } else { Change::Nothing },
                ..PLAIN
            },
            ..equip(anyone, |_, _, _| Change::Add(300, 300))
        },
    ),
];
