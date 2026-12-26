//! Monsters that give themselves up for a better one out of the deck.
use super::equips::{equip, PUT_ON};
use super::names::is_named;
use super::own_summons::SPECIAL_ONLY;
use super::Cards;
use crate::card::Card;
use crate::duel::{Duel, Position, Side};
use crate::effect::{Act, Cost, Effect, Rules, Use, EFFECT, NOTHING};
use crate::table::Spot;
use crate::worth::Change;

pub const CARDS: Cards = &[
    ("Metalzoa", SPECIAL_ONLY),
    ("Red-Eyes Black Metal Dragon", SPECIAL_ONLY),
    (
        "Zoa",
        Rules {
            power: Some(Effect {
                can_use: |duel, by| can_be_metal(duel, by, "Metalzoa"),
                run: |duel, by| become_next(duel, by, "Metalzoa"),
                ..GIVES_ITSELF_UP
            }),
            ..NOTHING
        },
    ),
    (
        "Red-Eyes B. Dragon",
        Rules {
            power: Some(Effect {
                can_use: |duel, by| can_be_metal(duel, by, "Red-Eyes Black Metal Dragon"),
                run: |duel, by| become_next(duel, by, "Red-Eyes Black Metal Dragon"),
                ..GIVES_ITSELF_UP
            }),
            ..NOTHING
        },
    ),
    (
        "Level Up!",
        Rules {
            power: Some(Effect {
                can_use: |duel, by| can_become(duel, by, carrier(duel, by), "Silent Magician LV8"),
                cost: Cost::Other(|duel, by| {
                    let monster = carrier(duel, by);
                    by.spot.into_iter().chain(monster).for_each(|spot| duel.tribute(spot));
                }),
                run: |duel, by| become_next(duel, by, "Silent Magician LV8"),
                ..EFFECT
            }),
            activate: Some(PUT_ON),
            ..equip(|duel, _, spot| is_named(duel, spot, "Silent Magician LV4"), |_, _, _| Change::Nothing)
        },
    ),
];

const GIVES_ITSELF_UP: Effect = Effect { cost: Cost::Other(|duel, by| by.spot.into_iter().for_each(|spot| duel.tribute(spot))), ..EFFECT };

fn can_be_metal(duel: &Duel, by: &Use, name: &str) -> bool {
    let is_metal = by.spot.is_some_and(|own| duel.equips(own).any(|equip| is_named(duel, equip, "Metalmorph")));
    let is_allowed = in_deck(duel, by.user, name).is_some_and(|next| duel.allows(Act::Play(next)));
    is_metal && is_allowed && can_become(duel, by, by.spot, name)
}

fn carrier(duel: &Duel, by: &Use) -> Option<Spot> {
    by.spot.and_then(|equip| duel.equipped(equip))
}

fn in_deck(duel: &Duel, side: Side, name: &str) -> Option<Card> {
    duel[side].deck.iter().copied().find(|&card| duel.name(card) == name)
}

fn can_become(duel: &Duel, by: &Use, monster: Option<Spot>, name: &str) -> bool {
    let has_room = |spot: Spot| spot.side == by.user && duel.allows(Act::UseZone(spot)) || duel.free_zone(by.user).is_some();
    let can_go = |spot: Spot| duel.can_tribute(spot) && has_room(spot);
    monster.is_some_and(can_go) && duel.allows(Act::SpecialSummon(by.user)) && in_deck(duel, by.user, name).is_some()
}

fn become_next(duel: &mut Duel, by: &Use, name: &str) {
    let Some(next) = in_deck(duel, by.user, name) else { return };
    if duel.free_zone(by.user).is_none() || !duel.allows(Act::SpecialSummon(by.user)) {
        return;
    }
    duel.ask_position(by.user, by, next, Position::Defense, move |duel, by, position| {
        duel.special_summon(by.user, next, position);
        duel.shuffle_deck(by.user);
    });
}
