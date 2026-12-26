use super::Cards;
use crate::card::Attribute;
use crate::duel::Duel;
use crate::effect::{used, Effect, Equip, Rules, Targets, EFFECT};
use crate::table::Spot;

pub const CARDS: Cards = &[
    ("Sword of Dark Destruction", equip(|duel, spot| duel.stats(spot).attribute == Attribute::Dark, |_, _| (400, -200))),
    (
        "Black Pendant",
        Rules {
            left_table: Some(Effect { run: |duel, by| duel.damage(by.user.other(), 500), ..EFFECT }),
            ..equip(|_, _| true, |_, _| (500, 0))
        },
    ),
];

/// A card for a face-up monster that fits, and what it adds to its attack and defense.
const fn equip(fits: fn(&Duel, Spot) -> bool, boost: fn(&Duel, Spot) -> (i32, i32)) -> Rules {
    let effect =
        Effect { target: Targets::OnTable(|duel, by, spot| duel.can_equip(by.card, spot)), run: |duel, by| duel.equip(by), ..EFFECT };
    Rules { equip: Some(Equip { fits, boost }), ..used(effect) }
}
