use super::Cards;
use crate::card::Race;
use crate::duel::Duel;
use crate::effect::{used, Boost, Effect, Rules, EFFECT};
use crate::table::{Spot, Zone};

pub const CARDS: Cards = &[
    ("Mountain", field(|duel, _, spot| helps(duel, spot, &[Race::Dragon, Race::WingedBeast, Race::Thunder]))),
    ("Sogen", field(|duel, _, spot| helps(duel, spot, &[Race::Warrior, Race::BeastWarrior]))),
];

/// There's only one field card for both players, so the other player's goes.
const fn field(boost: Boost) -> Rules {
    let effect = Effect {
        run: |duel, by| {
            let other = Spot { side: by.user.other(), zone: Zone::Field };
            if duel.is_there(by) && duel.is_face_up(other) {
                duel.destroy(&[other]);
            }
        },
        ..EFFECT
    };
    Rules { boost: Some(boost), ..used(effect) }
}

fn helps(duel: &Duel, spot: Spot, races: &[Race]) -> (i32, i32) {
    let is_helped = duel.card_at(spot).is_some_and(|card| races.contains(&duel.printed(card).race));
    if is_helped {
        (200, 200)
    } else {
        (0, 0)
    }
}
