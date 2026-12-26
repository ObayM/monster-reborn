use super::against_cards::other_targets;
use super::control::another_attacker;
use super::destroying::own_monster;
use super::names::{is_named, is_token};
use super::Cards;
use crate::card::Card;
use crate::duel::{Duel, Phase, Position, Side};
use crate::effect::{Effect, Moment, Targets, Use, EFFECT};
use crate::rules::{used, Act, Rules};
use crate::table::Spot;

/// Cards that turn an attack or another card to a different monster.
pub const CARDS: Cards = &[
    (
        "Shift",
        used(Effect {
            can_use: |duel, by| !others_to_attack(duel, by).is_empty() || !others_for_card(duel, by).is_empty(),
            target: Targets::Ask(|duel, by| {
                let is_for_card = !others_for_card(duel, by).is_empty();
                if is_for_card && !others_to_attack(duel, by).is_empty() {
                    duel.ask_yes_or_no(by.user, by, pick_other);
                } else {
                    pick_other(duel, by, !is_for_card);
                }
            }),
            run: |duel, by| match (duel.target(by), by.option) {
                (Some(_), CARD) => duel.redirect(by, by.targets[0]),
                (Some(target), _) if duel.declared_attack().is_some() => duel.redirect_attack(target),
                _ => {}
            },
            ..EFFECT
        }),
    ),
    (
        "Magical Hats",
        used(Effect {
            can_use: |duel, by| {
                let has_room = duel.free_zones(by.user).count() >= 2;
                let is_attacked = by.user != duel.active() && duel.phase() == Phase::Battle;
                is_attacked
                    && !hideable(duel, by).is_empty()
                    && has_room
                    && decoys(duel, by).len() >= 2
                    && duel.allows(Act::SpecialSummon(by.user))
            },
            run: |duel, by| {
                if (by.effect.can_use)(duel, by) {
                    duel.ask_spot(by.user, by, hideable(duel, by), |duel, by, spot| {
                        duel.ask_cards(by.user, by, decoys(duel, by), 2, false, move |duel, by, picked| hide(duel, by, spot, picked));
                    });
                }
            },
            ..EFFECT
        }),
    ),
    (
        "Dark Spirit of the Silent",
        used(Effect {
            can_use: |duel, by| {
                let is_open = |spot: Spot| spot.side != by.user && duel.allows(Act::Target(spot, by.card));
                matches!(by.moment, Some(Moment::Attack { attacker, .. }) if is_open(attacker))
            },
            target: Targets::OnTable(another_attacker),
            run: |duel, by| {
                let target = duel.target(by).filter(|&target| duel.declared_attack().is_some() && duel.is_face_up(target));
                if let Some(attacker) = target {
                    if duel.is_defending(attacker) {
                        duel.change_position(attacker);
                    }
                    duel.replace_attacker(attacker);
                }
            },
            ..EFFECT
        }),
    ),
    ("Jam Defender", Rules { power: Some(ATTACK_THE_JAM), ..used(ATTACK_THE_JAM) }),
];

const CARD: usize = 0;
const ATTACK: usize = 1;

fn pick_other(duel: &mut Duel, by: &Use, is_for_attack: bool) {
    duel.pick_option(if is_for_attack { ATTACK } else { CARD });
    let others = if is_for_attack { others_to_attack(duel, by) } else { others_for_card(duel, by) };
    duel.ask_target_of(by, others);
}

const ATTACK_THE_JAM: Effect = Effect {
    can_use: |duel, by| {
        let is_first = duel.answered(by).is_none_or(|link| link.by.card.id != by.card.id);
        is_first && attacked(by).is_some() && duel.working().any(|spot| is_other_jam(duel, by, spot))
    },
    target: Targets::OnTable(|duel, by, spot| is_other_jam(duel, by, spot) && duel.is_face_up(spot)),
    run: |duel, by| {
        let target = duel.target(by).filter(|&spot| duel.is_there(by) && duel.is_face_up(spot));
        if let Some(target) = target.filter(|_| duel.declared_attack().is_some()) {
            duel.redirect_attack(target);
        }
    },
    ..EFFECT
};

fn is_other_jam(duel: &Duel, by: &Use, spot: Spot) -> bool {
    own_monster(duel, by, spot) && is_named(duel, spot, "Revival Jam") && attacked(by) != Some(spot)
}

fn hideable(duel: &Duel, by: &Use) -> Vec<Spot> {
    duel.monsters().filter(|&spot| is_open_to(duel, by, spot) && !is_token(duel, spot)).collect()
}

fn decoys(duel: &Duel, by: &Use) -> Vec<Card> {
    let deck = duel[by.user].deck.iter().copied();
    deck.filter(|&card| !duel.kind(card).is_monster() && !duel.rules(card).is_unplayable).collect()
}

/// The monster lies face down among two cards that are no monsters, until the battle phase is over.
fn hide(duel: &mut Duel, by: &Use, spot: Spot, decoys: Vec<Card>) {
    let Some(hidden) = duel.card_at(spot) else { return };
    duel.all_at_once();
    if duel.allows(Act::FaceDown) {
        duel.turn_down(spot);
    }
    if !duel.is_defending(spot) {
        duel.change_position(spot);
    }
    for &decoy in &decoys {
        duel.special_summon(by.user, decoy, Position::Set);
        if let Some(spot) = duel.where_is(decoy) {
            duel.doom_after_battle(by, spot);
        }
    }
    duel.shuffle_set_monsters(by.user, &[decoys, vec![hidden]].concat());
    duel.shuffle_deck(by.user);
}

/// The own monster that's attacked.
fn attacked(by: &Use) -> Option<Spot> {
    match by.moment {
        Some(Moment::Attack { attacker, target }) if attacker.side != by.user => target,
        _ => None,
    }
}

/// Also when the attack goes at the player.
fn others_to_attack(duel: &Duel, by: &Use) -> Vec<Spot> {
    match by.moment {
        Some(Moment::Attack { attacker, target }) if attacker.side != by.user => {
            duel.monsters().filter(|&spot| Some(spot) != target && is_open_to(duel, by, spot)).collect()
        }
        _ => Vec::new(),
    }
}

fn is_open_to(duel: &Duel, by: &Use, spot: Spot) -> bool {
    own_monster(duel, by, spot) && duel.allows(Act::Target(spot, by.card))
}

/// The own monsters that the answered card would fit as well.
fn others_for_card(duel: &Duel, by: &Use) -> Vec<Spot> {
    let Some(card) = duel.answered(by).map(|link| &link.by).filter(|card| card.user != by.user) else { return Vec::new() };
    let first = Spot::monster(Side::A, 0);
    let mut others = match duel.target(card) {
        Some(target) if target.side == by.user => other_targets(duel, by),
        None if first.side == by.user && PICK_NOTHING.contains(&duel.name(card.card)) => {
            duel.monsters().filter(|&spot| spot != first).collect()
        }
        _ => Vec::new(),
    };
    others.retain(|&spot| is_open_to(duel, by, spot));
    others
}

/// They know their monster without a pick. The original takes that for a pick of the first player's first monster, so this
/// player can waste a Shift on them.
const PICK_NOTHING: [&str; 8] = [
    "Trap Hole",
    "House of Adhesive Tape",
    "Eatgaboon",
    "Negate Attack",
    "Magic Cylinder",
    "Enchanted Javelin",
    "Mask of Weakness",
    "Sebek's Blessing",
];
