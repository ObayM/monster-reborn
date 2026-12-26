use super::Cards;
use crate::card::{Attribute, Race};
use crate::duel::Duel;
use crate::effect::{used, Effect, Rules, EFFECT};
use crate::table::{Spot, Zone};
use crate::worth::Change;

pub const CARDS: Cards = &[
    ("Forest", field(|duel, _, spot| helps(duel, spot, &[Race::Insect, Race::Beast, Race::Plant, Race::BeastWarrior]))),
    ("Wasteland", field(|duel, _, spot| helps(duel, spot, &[Race::Dinosaur, Race::Zombie, Race::Rock]))),
    ("Mountain", field(|duel, _, spot| helps(duel, spot, &[Race::Dragon, Race::WingedBeast, Race::Thunder]))),
    ("Sogen", field(|duel, _, spot| helps(duel, spot, &[Race::Warrior, Race::BeastWarrior]))),
    (
        "Umi",
        field(|duel, _, spot| match duel.race(spot) {
            Race::Fish | Race::SeaSerpent | Race::Thunder | Race::Aqua => Change::Add(200, 200),
            Race::Machine | Race::Pyro => Change::Add(-200, -200),
            _ => Change::Nothing,
        }),
    ),
    (
        "Yami",
        field(|duel, _, spot| match duel.race(spot) {
            Race::Fiend | Race::Spellcaster => Change::Add(200, 200),
            Race::Fairy => Change::Add(-200, -200),
            _ => Change::Nothing,
        }),
    ),
    ("Gaia Power", field(|duel, _, spot| drives(duel, spot, Attribute::Earth))),
    ("Umiiruka", field(|duel, _, spot| drives(duel, spot, Attribute::Water))),
    ("Molten Destruction", field(|duel, _, spot| drives(duel, spot, Attribute::Fire))),
    ("Rising Air Current", field(|duel, _, spot| drives(duel, spot, Attribute::Wind))),
    ("Luminous Spark", field(|duel, _, spot| drives(duel, spot, Attribute::Light))),
    ("The Seal of Orichalcos", field(|duel, _, spot| drives(duel, spot, Attribute::Dark))),
    ("Chorus of Sanctuary", field(|duel, _, spot| if duel.is_defending(spot) { Change::Add(0, 500) } else { Change::Nothing })),
];

/// There's only one field card for both players, so the other player's goes.
const fn field(change: fn(&Duel, Spot, Spot) -> Change) -> Rules {
    let effect = Effect {
        always_runs: true,
        run: |duel, by| {
            let other = Spot { side: by.user.other(), zone: Zone::Field };
            if duel.is_there(by) && duel.is_face_up(other) {
                duel.destroy(&[other]);
            }
            let now = duel.next_number();
            if let Some(state) = duel.own_state(by) {
                state.since = now;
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

fn drives(duel: &Duel, spot: Spot, attribute: Attribute) -> Change {
    if duel.attribute(spot) == attribute {
        Change::Add(500, -400)
    } else {
        Change::Nothing
    }
}
