use super::Cards;
use crate::card::Attribute;
use crate::duel::Duel;
use crate::effect::{used, Effect, Equip, On, Rules, Targets, EFFECT};
use crate::table::Spot;
use crate::worth::Change;

pub const CARDS: Cards = &[
    ("Sword of Dark Destruction", equip(|duel, spot| duel.attribute(spot) == Attribute::Dark, |_, _, _| Change::Add(400, -200))),
    (
        "Black Pendant",
        Rules {
            on: &[(On::LeftTable, Effect { run: |duel, by| duel.damage(by.user.other(), 500), ..EFFECT })],
            ..equip(|_, _| true, |_, _, _| Change::Add(500, 0))
        },
    ),
];

/// A card for a face-up monster that fits, and what it does to it.
const fn equip(fits: fn(&Duel, Spot) -> bool, change: fn(&Duel, Spot, Spot) -> Change) -> Rules {
    let effect =
        Effect { target: Targets::OnTable(|duel, by, spot| duel.can_equip(by.card, spot)), run: |duel, by| duel.equip(by), ..EFFECT };
    Rules { equip: Some(Equip { fits, change }), ..used(effect) }
}
