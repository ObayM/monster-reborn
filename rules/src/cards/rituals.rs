//! Ritual spells and what brings them.
use super::Cards;
use crate::card::{Card, Frame, Kind, Spell};
use crate::duel::{Duel, Position, Side, ZONES};
use crate::effect::{Effect, Use, EFFECT};
use crate::rules::{used, Act, On, Rules, NOTHING};
use crate::table::{Spot, Zone};

/// Each ritual spell, the monster it brings and the levels that have to be given up for it.
const RITUALS: &[(&str, &str, u8)] = &[
    ("Black Illusion Ritual", "Relinquished", 1),
    ("Black Luster Ritual", "Black Luster Soldier", 8),
    ("Contract with the Dark Master", "Dark Master - Zorc", 8),
    ("Curse of the Masked Beast", "The Masked Beast", 8),
    ("Dark Magic Ritual", "Magician of Black Chaos", 8),
    ("Dawn of the Herald", "Herald of Perfection", 6),
    ("Fortress Whale's Oath", "Fortress Whale", 7),
    ("Garma Sword Oath", "Garma Sword", 7),
    ("Gishki Ceremonial Mirror", "Evigishki Tetrogre", 6),
    ("Incandescent Ordeal", "Legendary Flame Lord", 6),
    ("Resurrection of Chakra", "Chakra", 7),
    ("Ritual of Destruction", "Garlandolf, King of Destruction", 7),
    ("Ritual of Grace", "Divine Grace - Northwemko", 7),
    ("Shinato's Ark", "Shinato, King of a Higher Plane", 8),
    ("Synthesis Spell", "Lycanthrope", 6),
    ("Zera Ritual", "Zera The Mant", 8),
];

const RITUAL: Rules = used(Effect {
    can_use: can_perform,
    run: |duel, by| {
        if can_perform(duel, by) {
            if let Some((_, levels)) = ritual(duel, by) {
                pay(duel, by, levels, u8::MAX);
            }
        }
    },
    ..EFFECT
});

pub const CARDS: Cards = &[
    ("Black Illusion Ritual", RITUAL),
    ("Black Luster Ritual", RITUAL),
    ("Contract with the Dark Master", RITUAL),
    ("Curse of the Masked Beast", RITUAL),
    ("Dark Magic Ritual", RITUAL),
    ("Dawn of the Herald", RITUAL),
    ("Fortress Whale's Oath", RITUAL),
    ("Garma Sword Oath", RITUAL),
    ("Gishki Ceremonial Mirror", RITUAL),
    ("Incandescent Ordeal", RITUAL),
    ("Resurrection of Chakra", RITUAL),
    ("Ritual of Destruction", RITUAL),
    ("Ritual of Grace", RITUAL),
    ("Shinato's Ark", RITUAL),
    ("Synthesis Spell", RITUAL),
    ("Zera Ritual", RITUAL),
    (
        "Senju of the Thousand Hands",
        Rules {
            on: &[(
                On::NormalSummoned,
                Effect {
                    run: |duel, by| {
                        offer(duel, by, |duel, card| duel.printed(card).frame == Frame::Ritual);
                    },
                    ..EFFECT
                },
            )],
            ..NOTHING
        },
    ),
    (
        "Sonic Bird",
        Rules {
            on: &[(
                On::NormalSummoned,
                Effect { run: |duel, by| offer(duel, by, |duel, card| duel.kind(card) == Kind::Spell(Spell::Ritual)), ..EFFECT },
            )],
            ..NOTHING
        },
    ),
];

/// Lets them take a card like that from the deck, if they want to.
fn offer(duel: &mut Duel, by: &Use, fits: fn(&Duel, Card) -> bool) {
    let found: Vec<Card> = duel.in_deck(by.user).filter(|&card| fits(duel, card)).collect();
    if found.is_empty() {
        return;
    }
    duel.ask_yes_or_no(by.user, by, move |duel, by, yes| {
        if yes {
            duel.ask_card(by.user, by, found.clone(), |duel, by, card| {
                duel.deck_to_hand(by.user, card);
                duel.shuffle_deck(by.user);
            });
        }
    });
}

/// The monster this spell is for, and its levels.
fn ritual(duel: &Duel, by: &Use) -> Option<(&'static str, u8)> {
    RITUALS.iter().find(|(spell, ..)| *spell == duel.name(by.card)).map(|&(_, monster, levels)| (monster, levels))
}

/// Where the first copy of the monster lies in the hand.
fn in_hand(duel: &Duel, side: Side, monster: &str) -> Option<usize> {
    duel[side].hand.iter().position(|&card| duel.name(card) == monster && duel.allows(Act::Play(card)))
}

fn level(duel: &Duel, card: Card) -> u8 {
    duel.printed(card).level
}

/// The levels of the hand that could be given up, without the monster that's needed and the card at `but`.
fn hand_levels(duel: &Duel, side: Side, monster: &str, but: Option<Spot>) -> Vec<u8> {
    let mut is_kept = false;
    let mut levels = Vec::new();
    for (place, &card) in duel[side].hand.iter().enumerate() {
        if but == Some(Spot { side, zone: Zone::Hand(place) }) {
            continue;
        }
        if !is_kept && duel.name(card) == monster {
            is_kept = true;
        } else {
            levels.push(level(duel, card));
        }
    }
    levels
}

fn table_levels(duel: &Duel, side: Side, but: Option<Spot>) -> Vec<u8> {
    let spots = duel.possible_tributes(side).into_iter().filter(|&spot| Some(spot) != but);
    spots.filter_map(|spot| duel.card_at(spot)).map(|card| level(duel, card)).collect()
}

fn can_perform(duel: &Duel, by: &Use) -> bool {
    let Some((monster, needed)) = ritual(duel, by) else { return false };
    let side = by.user;
    let can_tribute_hand = duel.allows(Act::Tribute(Spot { side, zone: Zone::Hand(0) }));
    if !duel.allows(Act::SpecialSummon(side)) || !can_tribute_hand || in_hand(duel, side, monster).is_none() {
        return false;
    }
    if duel.free_zone(side).is_none() {
        let zones = (0..ZONES).map(|zone| Spot::monster(side, zone));
        return zones.into_iter().any(|spot| can_pay(duel, by, spot, needed, u8::MAX) && duel.allows(Act::UseZone(spot)));
    }
    let levels = hand_levels(duel, side, monster, None).into_iter().chain(table_levels(duel, side, None));
    levels.map(u32::from).sum::<u32>() >= u32::from(needed)
}

/// Whether this card can be given up, with the rest still able to make up the levels. No single card may be more
/// than `cap` over what's needed, which is the lowest level given up so far.
fn can_pay(duel: &Duel, by: &Use, spot: Spot, needed: u8, cap: u8) -> bool {
    let Some((monster, _)) = ritual(duel, by) else { return false };
    let Some(card) = duel.card_at(spot).filter(|&card| duel.kind(card).is_monster()) else { return false };
    if spot.monster_zone().is_some() {
        let has_room = duel.free_zone(by.user).is_some() || duel.allows(Act::UseZone(spot));
        if !duel.possible_tributes(by.user).contains(&spot) || !has_room {
            return false;
        }
    } else {
        let copies = duel[by.user].hand.iter().filter(|&&other| duel.name(other) == monster).count();
        if duel.free_zone(by.user).is_none() || duel.name(card) == monster && copies < 2 {
            return false;
        }
    }
    let (level, needed, cap) = (i32::from(level(duel, card)), i32::from(needed), i32::from(cap));
    if level >= needed && level < needed + cap {
        return true;
    }
    let others = [hand_levels(duel, by.user, monster, Some(spot)), table_levels(duel, by.user, Some(spot))].concat();
    adds_up(&others, needed - level, cap.min(level))
}

fn adds_up(levels: &[u8], target: i32, cap: i32) -> bool {
    (0..levels.len()).rev().any(|last| {
        let level = i32::from(levels[last]);
        if level < target {
            last != 0 && adds_up(&levels[..last], target - level, cap.min(level))
        } else {
            level < target + cap
        }
    })
}

fn pay(duel: &mut Duel, by: &Use, needed: u8, cap: u8) {
    if needed == 0 {
        return summon(duel, by);
    }
    let hand = (0..duel[by.user].hand.len()).map(Zone::Hand);
    let places = hand.chain((0..ZONES).map(Zone::Monster)).map(|zone| Spot { side: by.user, zone });
    let spots = places.filter(|&spot| can_pay(duel, by, spot, needed, cap)).collect();
    duel.ask_spot(by.user, by, spots, move |duel, by, spot| {
        let Some(card) = duel.card_at(spot) else { return };
        let level = level(duel, card);
        if spot.monster_zone().is_some() {
            duel.tribute(spot);
        } else {
            duel.hand_to_graveyard(card);
        }
        pay(duel, by, needed.saturating_sub(level), cap.min(level));
    });
}

fn summon(duel: &mut Duel, by: &Use) {
    let Some(card) = ritual(duel, by).and_then(|(monster, _)| Some(duel[by.user].hand[in_hand(duel, by.user, monster)?])) else {
        return;
    };
    if duel.free_zone(by.user).is_some() {
        duel.ask_position(by.user, by, card, Position::Defense, move |duel, by, position| {
            duel.special_summon(by.user, card, position);
            duel.summoned_properly(card);
        });
    }
}
