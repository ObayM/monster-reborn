use super::Cards;
use crate::card::Race;
use crate::duel::Duel;
use crate::effect::{used, Effect, Rules, EFFECT};
use crate::table::{Spot, Zone};
use crate::worth::Change;

pub const CARDS: Cards = &[
    ("Mountain", field(|duel, _, spot| helps(duel, spot, &[Race::Dragon, Race::WingedBeast, Race::Thunder]))),
    ("Sogen", field(|duel, _, spot| helps(duel, spot, &[Race::Warrior, Race::BeastWarrior]))),
    (
        "Yami",
        field(|duel, _, spot| match duel.race(spot) {
            Race::Fiend | Race::Spellcaster => Change::Add(200, 200),
            Race::Fairy => Change::Add(-200, -200),
            _ => Change::Nothing,
        }),
    ),
];

/// There's only one field card for both players, so the other player's goes.
const fn field(change: fn(&Duel, Spot, Spot) -> Change) -> Rules {
    let effect = Effect {
        run: |duel, by| {
            let other = Spot { side: by.user.other(), zone: Zone::Field };
            if duel.is_there(by) && duel.is_face_up(other) {
                duel.destroy(&[other]);
            }
        },
        ..EFFECT
    };
    Rules { change: Some(change), ..used(effect) }
}

fn helps(duel: &Duel, spot: Spot, races: &[Race]) -> Change {
    if races.contains(&duel.race(spot)) {
        Change::Add(200, 200)
    } else {
        Change::Nothing
    }
}
