use super::names::is_named;
use super::Cards;
use crate::card::{Attribute, Race};
use crate::duel::{Duel, Side};
use crate::effect::{Effect, EFFECT};
use crate::rules::{used, Act, Rules, NOTHING};
use crate::table::{Spot, Zone};
use crate::worth::Change;

pub const CARDS: Cards = &[
    ("Forest", field(|duel, _, spot| helps(duel, spot, &[Race::Insect, Race::Beast, Race::Plant, Race::BeastWarrior]))),
    ("Wasteland", field(|duel, _, spot| helps(duel, spot, &[Race::Dinosaur, Race::Zombie, Race::Rock]))),
    ("Mountain", field(|duel, _, spot| helps(duel, spot, &[Race::Dragon, Race::WingedBeast, Race::Thunder]))),
    ("Sogen", field(|duel, _, spot| helps(duel, spot, &[Race::Warrior, Race::BeastWarrior]))),
    (
        "Umi",
        Rules {
            takes_along: Some(|duel, own, other, _| {
                let is_replaced = duel.is_face_up(Spot { side: own.side.other(), zone: Zone::Field });
                duel.is_face_up(own) && !is_replaced && is_tornado_wall(duel, other)
            }),
            ..field(|duel, _, spot| match duel.race(spot) {
                Race::Fish | Race::SeaSerpent | Race::Thunder | Race::Aqua => Change::Add(200, 200),
                Race::Machine | Race::Pyro => Change::Add(-200, -200),
                _ => Change::Nothing,
            })
        },
    ),
    (
        "Tornado Wall",
        Rules {
            forbids: Some(|duel, own, act| act == Act::BattleDamage(own.side) && is_terrain(duel, "Umi")),
            ..used(Effect { can_use: |duel, _| is_terrain(duel, "Umi"), ..EFFECT })
        },
    ),
    ("Divine Dragon Aquabizarre", IGNORES_SPELLS),
    (
        "The Legendary Fisherman",
        Rules { forbids: Some(|duel, own, act| act == Act::BeAttacked(own) && is_terrain(duel, "Umi")), ..IGNORES_SPELLS },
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

const IGNORES_SPELLS: Rules = Rules { ignores_spells: Some(|duel, _| is_terrain(duel, "Umi")), ..NOTHING };

/// There's only one field card for both players, so the other player's goes.
pub(super) const fn field(change: fn(&Duel, Spot, Spot) -> Change) -> Rules {
    let effect = Effect {
        always_runs: true,
        run: |duel, by| {
            let other = Spot { side: by.user.other(), zone: Zone::Field };
            // the original doesn't make a terrain that the other player's card seems to have made already
            let is_same = duel.card_at(other).is_some_and(|card| card.id == by.card.id);
            let is_no_terrain = is_same && !makes_terrain(duel, other);
            if duel.is_there(by) && duel.is_face_up(other) {
                let was_umi = is_named(duel, other, "Umi");
                duel.destroy(&[other]);
                if was_umi && duel.name(by.card) != "Umi" {
                    duel.destroy_where(is_tornado_wall);
                }
            }
            let now = duel.next_number();
            if let Some(state) = duel.own_state(by) {
                state.since = now;
                state.is_no_terrain = is_no_terrain;
            }
        },
        ..EFFECT
    };
    Rules { change: Some(change), ..used(effect) }
}

/// Whether this field card makes the terrain now, even if another card keeps it from working.
pub fn is_terrain(duel: &Duel, name: &str) -> bool {
    let fields = [Side::A, Side::B].map(|side| Spot { side, zone: Zone::Field });
    fields.into_iter().any(|spot| makes_terrain(duel, spot) && is_named(duel, spot, name))
}

fn makes_terrain(duel: &Duel, spot: Spot) -> bool {
    duel.is_face_up(spot) && duel.state(spot).is_some_and(|state| !state.in_use && !state.is_no_terrain)
}

fn is_tornado_wall(duel: &Duel, spot: Spot) -> bool {
    let works = duel.is_face_up(spot) && duel.state(spot).is_some_and(|state| !state.negated);
    works && is_named(duel, spot, "Tornado Wall")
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
