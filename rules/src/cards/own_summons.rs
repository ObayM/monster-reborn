//! Monsters that come out of the hand on their own, and what they do besides.
use crate::card::{Attribute, Card, Kind, Race};
use crate::duel::{Duel, Event, Phase, Position, Side};
use crate::effect::{Act, Cost, Duty, Effect, Fits, On, OwnSummon, Rules, SpecialOnly, Targets, Use, COMES_OUT, EFFECT, NOTHING};
use crate::fighting::{Fighting, PLAIN};
use crate::question::{Ask, Choice};
use crate::table::{Spot, Zone};
use crate::worth::Change;
use super::names::is_named;
use super::removing::pays_with_monsters;
use super::reviving::can_bring_back;
use super::{cannot_attack_now, Cards};

pub const CARDS: Cards = &[
    (
        "Black Luster Soldier - Envoy of the Beginning",
        Rules {
            change: Some(|duel, own, spot| {
                let is_fighting = duel.phase() == Phase::Battle && spot.side == duel.active() && spot.side != own.side;
                Change::Add(if is_fighting { -300 } else { 0 }, 0)
            }),
            ..takes_from_graveyard::<2>()
        },
    ),
    (
        "Blaster, Dragon Ruler of Infernos",
        Rules { own_change: Some(|duel, own| in_battle(duel, own.side == duel.active())), ..takes_from_graveyard::<1>() },
    ),
    (
        "Redox, Dragon Ruler of Boulders",
        Rules { own_change: Some(|duel, own| in_battle(duel, own.side != duel.active())), ..takes_from_graveyard::<1>() },
    ),
    ("Tidal, Dragon Ruler of Waterfalls", Rules { standby: turns_one::<26>(), ..takes_from_graveyard::<1>() }),
    ("Tempest, Dragon Ruler of Storms", Rules { end: turns_one::<17>(), ..takes_from_graveyard::<1>() }),
    ("Toon Gemini Elf", toon(&[])),
    ("Toon Dark Magician Girl", toon(&[anything])),
    ("Toon Summoned Skull", toon(&[anything])),
    ("Blue-Eyes Toon Dragon", toon(&[anything, anything])),
    ("Scary Moth", comes_out_for(&[|duel, _, spot| is_in_cocoon(duel, spot, 2)])),
    ("Great Moth", comes_out_for(&[|duel, _, spot| is_in_cocoon(duel, spot, 4)])),
    ("Perfectly Ultimate Great Moth", comes_out_for(&[|duel, _, spot| is_in_cocoon(duel, spot, 6)])),
    (
        "Knight of Destiny",
        comes_out_for(&[
            |duel, _, spot| is_named(duel, spot, "Legendary Knight Timaeus"),
            |duel, _, spot| is_named(duel, spot, "Legendary Knight Critias"),
            |duel, _, spot| is_named(duel, spot, "Legendary Knight Hermos"),
        ]),
    ),
    (
        "La Jinn the Mystical Genie of the Lamp",
        Rules {
            summons_itself: Some(OwnSummon { can: |duel, _| duel.working().any(|spot| is_named(duel, spot, "Ancient Lamp")), ..COMES_OUT }),
            ..NOTHING
        },
    ),
    (
        "Ancient Lamp",
        Rules {
            on: &[(
                On::Attacked,
                Effect {
                    can_use: |duel, by| {
                        duel.fight().is_some_and(|fight| fight.was_set) && by.spot.is_some_and(|own| duel.is_defending(own))
                    },
                    target: Targets::UpTo(1, |duel, by, spot| {
                        let is_attacker = duel.fight().is_some_and(|fight| fight.attacker.spot == spot);
                        spot.side != by.user && duel.monster(spot).is_some() && !is_attacker
                    }),
                    run: |duel, by| duel.target(by).into_iter().for_each(|spot| duel.redirect_attack(spot)),
                    ..EFFECT
                },
            )],
            ..NOTHING
        },
    ),
    (
        "The Fiend Megacyber",
        Rules {
            summons_itself: Some(OwnSummon {
                can: |duel, by| duel[by.user].occupied().count() + 1 < duel[by.user.other()].occupied().count(),
                ..COMES_OUT
            }),
            ..NOTHING
        },
    ),
    (
        "Gilasaurus",
        Rules {
            summons_itself: Some(OwnSummon {
                can: |duel, by| duel.free_zone(by.user).is_some(),
                pay: Some(|duel, by, position| {
                    duel.special_summon(by.user, by.card, position);
                    duel.queue(Use::new(by.card, by.user, None, &LETS_REVIVE));
                }),
                ..COMES_OUT
            }),
            ..NOTHING
        },
    ),
    ("Swift Gaia the Fierce Knight", Rules { needs_no_tributes: Some(|duel, side| duel[side].hand.len() == 1), ..NOTHING }),
    ("Silent Magician LV8", SPECIAL_ONLY),
    ("Harpie Lady Sisters", SPECIAL_ONLY),
    (
        "Valkyrion the Magna Warrior",
        Rules {
            power: Some(Effect {
                can_use: |duel, by| duel.free_zones(by.user).count() >= 2 && can_revive_magnets(duel, by.user),
                cost: Cost::Tribute(1, |_, by, spot| by.spot == Some(spot)),
                run: |duel, by| {
                    if duel.free_zones(by.user).count() >= 3 && can_revive_magnets(duel, by.user) {
                        duel.all_at_once();
                        revive_magnets(duel, by, MAGNETS);
                    }
                },
                ..EFFECT
            }),
            ..comes_out_paying(can_give_magnets, |duel, by, position| give_magnets(duel, by, position, MAGNETS))
        },
    ),
];

const MAGNETS: &[&str] = &["Alpha The Magnet Warrior", "Beta The Magnet Warrior", "Gamma The Magnet Warrior"];

pub(super) const SPECIAL_ONLY: Rules = Rules { special_only: Some(SpecialOnly::ByItself), ..NOTHING };

/// A monster that only comes out when these are given up.
pub(super) const fn comes_out_for(tributes: &'static [Fits]) -> Rules {
    Rules { summons_itself: Some(OwnSummon { tributes, ..COMES_OUT }), ..SPECIAL_ONLY }
}

pub(super) const fn comes_out_paying(can: fn(&Duel, &Use) -> bool, pay: fn(&mut Duel, &Use, Position)) -> Rules {
    Rules { summons_itself: Some(OwnSummon { can, pay: Some(pay), ..COMES_OUT }), ..SPECIAL_ONLY }
}

pub(super) fn anything(_: &Duel, _: &Use, _: Spot) -> bool {
    true
}

const fn toon(tributes: &'static [Fits]) -> Rules {
    Rules {
        special_only: Some(SpecialOnly::With(has_toon_world)),
        summons_itself: Some(OwnSummon { can: |duel, by| has_toon_world(duel, by.user), tributes, ..COMES_OUT }),
        fighting: Fighting {
            directly: |duel, own| !has_toon(duel, own.side.other()),
            can_fight: |duel, _, target| !has_toon(duel, target.side) || is_working_toon(duel, target),
            cost: Cost::Life(500),
            ..PLAIN
        },
        watches: Some(|duel, own, event| {
            if matches!(event, Event::Summoned { spot, .. } if spot == own) {
                cannot_attack_now(duel, own);
            }
        }),
        ..NOTHING
    }
}

fn has_toon_world(duel: &Duel, side: Side) -> bool {
    duel.spells().any(|spot| spot.side == side && duel.is_face_up(spot) && is_named(duel, spot, "Toon World"))
}

/// Whether this is a Petit Moth that was in its cocoon for so many turns.
fn is_in_cocoon(duel: &Duel, spot: Spot, turns: u8) -> bool {
    let is_ready = |cocoon| is_named(duel, cocoon, "Cocoon of Evolution") && duel.state(cocoon).is_some_and(|state| state.turns >= turns);
    is_named(duel, spot, "Petit Moth") && duel.equips(spot).any(is_ready)
}

/// It takes so many monsters of its own attribute out of the duel.
const fn takes_from_graveyard<const COUNT: usize>() -> Rules {
    comes_out_paying(
        |duel, by| can_take(duel, by, COUNT, same_attribute),
        |duel, by, position| take_from_graveyard(duel, by, position, COUNT, same_attribute),
    )
}

fn same_attribute(duel: &Duel, by: &Use, _: Race, attribute: Attribute) -> bool {
    attribute == duel.printed(by.card).attribute
}

fn in_battle(duel: &Duel, is_its_turn: bool) -> Change {
    Change::Add(if is_its_turn && duel.phase() == Phase::Battle { 300 } else { 0 }, 0)
}

/// In the other player's turn it can switch one of their monsters.
const fn turns_one<const ORDER: u8>() -> Option<Duty> {
    const TURNS_ONE: Effect = Effect {
        cost: Cost::Offer(&Cost::Free),
        target: Targets::OnTable(|duel, by, spot| spot.side != by.user && duel.monster(spot).is_some() && duel.is_face_up(spot)),
        run: |duel, by| {
            if let Some(spot) = duel.target(by).filter(|&spot| duel.is_face_up(spot)) {
                duel.lock_position(spot);
                duel.change_position(spot);
            }
        },
        ..EFFECT
    };
    Some(Duty {
        order: ORDER,
        in_graveyard: false,
        run: |duel, by| {
            if by.user != duel.active() {
                duel.queue(Use::new(by.card, by.user, by.spot, &TURNS_ONE));
            }
        },
    })
}

type Takes = fn(&Duel, &Use, Race, Attribute) -> bool;

/// Whether it can come out for so many monsters that fit, out of its player's graveyard.
pub(super) fn can_take(duel: &Duel, by: &Use, count: usize, fits: Takes) -> bool {
    let has_enough = if pays_with_monsters(duel, by) {
        on_table(duel, by, fits).len() >= count
    } else {
        duel.free_zone(by.user).is_some() && in_graveyard(duel, by, fits, &[]).len() >= count
    };
    has_enough && duel.allows(Act::RemoveBuried(by.user))
}

fn in_graveyard(duel: &Duel, by: &Use, fits: Takes, without: &[Card]) -> Vec<Card> {
    let can_go = |card: &Card| match duel.kind(*card) {
        Kind::Monster(stats) => fits(duel, by, stats.race, stats.attribute) && !without.contains(card),
        _ => false,
    };
    duel[by.user].graveyard.iter().copied().filter(can_go).collect()
}

fn on_table(duel: &Duel, by: &Use, fits: Takes) -> Vec<Spot> {
    duel.monsters().filter(|&spot| spot.side == by.user && fits(duel, by, duel.race(spot), duel.attribute(spot))).collect()
}

/// They go out of the duel for it.
pub(super) fn take_from_graveyard(duel: &mut Duel, by: &Use, position: Position, count: usize, fits: Takes) {
    if pays_with_monsters(duel, by) {
        take_from_table(duel, by, position, count, fits);
    } else {
        take_more(duel, by, position, count, fits, Vec::new());
    }
}

fn take_from_table(duel: &mut Duel, by: &Use, position: Position, count: usize, fits: Takes) {
    if count == 0 {
        return duel.special_summon(by.user, by.card, position);
    }
    duel.ask_spot(by.user, by, on_table(duel, by, fits), move |duel, by, spot| {
        duel.remove_at(spot);
        take_from_table(duel, by, position, count - 1, fits);
    });
}

fn take_more(duel: &mut Duel, by: &Use, position: Position, count: usize, fits: Takes, picked: Vec<Card>) {
    if picked.len() == count {
        picked.into_iter().for_each(|card| duel.remove(card));
        return duel.special_summon(by.user, by.card, position);
    }
    duel.ask_card(by.user, by, in_graveyard(duel, by, fits, &picked), move |duel, by, card| {
        let picked = picked.iter().copied().chain([card]).collect();
        take_more(duel, by, position, count, fits, picked);
    });
}

/// After Gilasaurus came out by itself the other player can bring a monster back.
const LETS_REVIVE: Effect = Effect {
    can_use: |duel, by| can_bring_back(duel, by.user.other()),
    run: |duel, by| {
        let side = by.user.other();
        if can_bring_back(duel, side) {
            duel.ask_yes_or_no(side, by, move |duel, by, yes| {
                if yes {
                    duel.ask_card(side, by, duel.own_revivable(side), move |duel, by, card| {
                        duel.ask_to_summon(side, by, card, Position::Defense);
                    });
                }
            });
        }
    },
    ..EFFECT
};

fn magnet_in_graveyard(duel: &Duel, side: Side, name: &str) -> Option<Card> {
    duel[side].graveyard.iter().copied().find(|&card| duel.name(card) == name)
}

fn can_revive_magnets(duel: &Duel, side: Side) -> bool {
    duel.allows(Act::SpecialSummon(side)) && MAGNETS.iter().all(|name| magnet_in_graveyard(duel, side, name).is_some())
}

fn revive_magnets(duel: &mut Duel, by: &Use, names: &'static [&'static str]) {
    let Some((name, later)) = names.split_first() else { return };
    let Some(card) = magnet_in_graveyard(duel, by.user, name) else { return revive_magnets(duel, by, later) };
    duel.ask_position(by.user, by, card, Position::Defense, move |duel, by, position| {
        duel.special_summon(by.user, card, position);
        revive_magnets(duel, by, later);
    });
}

/// The magnet warriors of this name that can be given up, on the table and in the hand. One has to make room.
fn magnets(duel: &Duel, side: Side, name: &str, later: &[&str]) -> Vec<Spot> {
    let is_one = |spot: &Spot, name: &str| duel.card_at(*spot).is_some_and(|card| duel.name(card) == name);
    let on_table = duel.possible_tributes(side);
    let has_room = duel.free_zone(side).is_some() || on_table.iter().any(|spot| later.iter().any(|name| is_one(spot, name)));
    let hand = (0..duel[side].hand.len()).filter(|_| has_room).map(|place| Spot { side, zone: Zone::Hand(place) });
    on_table.iter().copied().chain(hand).filter(|spot| is_one(spot, name)).collect()
}

fn can_give_magnets(duel: &Duel, by: &Use) -> bool {
    let is_there = |(i, name): (usize, &&str)| !magnets(duel, by.user, name, &MAGNETS[i + 1..]).is_empty();
    duel.allows(Act::Tribute(Spot { side: by.user, zone: Zone::Hand(0) })) && MAGNETS.iter().enumerate().all(is_there)
}

fn give_magnets(duel: &mut Duel, by: &Use, position: Position, names: &'static [&'static str]) {
    let Some((name, later)) = names.split_first() else { return duel.special_summon(by.user, by.card, position) };
    duel.ask_for(by.user, by, Ask::Tribute(magnets(duel, by.user, name, later)), move |duel, by, choice| {
        let Choice::Spot(spot) = choice else { return };
        match spot.zone {
            Zone::Hand(_) => duel.card_at(spot).into_iter().for_each(|card| duel.throw_away(card)),
            _ => duel.tribute(spot),
        }
        give_magnets(duel, by, position, later);
    });
}

fn is_working_toon(duel: &Duel, spot: Spot) -> bool {
    duel.works(spot) && duel.rules_at(spot).is_some_and(|rules| matches!(rules.special_only, Some(SpecialOnly::With(_))))
}

fn has_toon(duel: &Duel, side: Side) -> bool {
    duel.monsters().any(|spot| spot.side == side && is_working_toon(duel, spot))
}
