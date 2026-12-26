use super::names::copies_in_graveyard;
use super::Cards;
use crate::duel::{Duel, Side};
use crate::effect::{Effect, Moment, Use, EFFECT};
use crate::marks::PlayerMark;
use crate::rules::{used, Act, Rules, NOTHING};
use crate::table::Spot;
use crate::worth::Change;

pub const CARDS: Cards = &[
    (
        "Mirror Force",
        used(Effect {
            can_use: |duel, by| attacker(by).is_some() && duel.monsters().any(|spot| is_attacking(duel, spot, by.user.other())),
            run: |duel, by| duel.destroy_where(|duel, spot| is_attacking(duel, spot, by.user.other())),
            ..EFFECT
        }),
    ),
    (
        "Widespread Ruin",
        used(Effect {
            can_use: |duel, by| attacker(by).is_some() && !strongest_attackers(duel, by.user.other()).is_empty(),
            run: |duel, by| match strongest_attackers(duel, by.user.other())[..] {
                [] => {}
                [spot] => duel.destroy(&[spot]),
                ref spots => duel.ask_spot(by.user, by, spots.to_vec(), |duel, _, spot| duel.destroy(&[spot])),
            },
            ..EFFECT
        }),
    ),
    (
        "Enchanted Javelin",
        used(Effect {
            can_use: is_attacked,
            run: |duel, by| {
                if let Some(spot) = attacker(by).filter(|&spot| duel.declared_attack().is_some() && duel.is_face_up(spot)) {
                    duel.gain_life(by.user, duel.stats(spot).attack);
                }
            },
            ..EFFECT
        }),
    ),
    (
        "Magic Cylinder",
        used(Effect {
            can_use: is_attacked,
            run: |duel, by| {
                if let Some(spot) = attacker(by).filter(|&spot| duel.declared_attack().is_some() && duel.is_face_up(spot)) {
                    duel.call_off_attack(spot);
                    duel.damage(spot.side, duel.stats(spot).attack);
                }
            },
            ..EFFECT
        }),
    ),
    (
        "Negate Attack",
        used(Effect {
            can_use: is_attacked,
            run: |duel, by| {
                if let Some(spot) = attacker(by) {
                    duel.call_off_attack(spot);
                    duel.end_battle();
                }
            },
            ..EFFECT
        }),
    ),
    (
        "Mask of Weakness",
        Rules {
            fits: |moment| matches!(moment, Moment::Met { .. }),
            ..used(Effect {
                can_use: |duel, by| fighting(by).is_some_and(|spot| duel.is_face_up(spot) && duel.allows(Act::Target(spot, by.card))),
                run: |duel, by| {
                    if let Some(spot) = fighting(by).filter(|&spot| duel.is_face_up(spot)) {
                        duel.mark(by, spot, Change::Add(-700, 0));
                    }
                },
                ..EFFECT
            })
        },
    ),
    (
        "Destruction Punch",
        Rules {
            fits: |moment| matches!(moment, Moment::Compared { .. }),
            ..used(Effect {
                can_use: |duel, by| {
                    let holds = matches!(by.moment, Some(Moment::Compared { attack, opposing }) if attack < opposing);
                    let defends = duel.fight().and_then(|fight| fight.target).is_some_and(|target| target.is_defending);
                    by.user != duel.active() && holds && defends
                },
                run: |duel, by| {
                    if let Some(target) = duel.fight().and_then(|fight| fight.target) {
                        duel.mark(by, target.spot, Change::DestroysAttackers);
                    }
                },
                ..EFFECT
            })
        },
    ),
    (
        "Attack and Receive",
        Rules {
            fits: |moment| matches!(moment, Moment::BattleDamage(_) | Moment::Damage(_)),
            ..used(Effect {
                can_use: |_, by| matches!(by.moment, Some(Moment::BattleDamage(side) | Moment::Damage(side)) if side == by.user),
                run: |duel, by| {
                    duel.damage(by.user.other(), 700);
                    for _ in 0..copies_in_graveyard(duel, by) {
                        duel.damage(by.user.other(), 300);
                    }
                },
                ..EFFECT
            })
        },
    ),
    (
        "Windstorm of Etaqua",
        used(Effect {
            can_use: |duel, by| !face_up_opponents(duel, by).is_empty(),
            run: |duel, by| face_up_opponents(duel, by).into_iter().for_each(|spot| duel.change_position(spot)),
            ..EFFECT
        }),
    ),
    ("Waboku", used(Effect { run: |duel, by| duel.mark_player(by.user, PlayerMark::SafeInBattle, 0), ..EFFECT })),
    ("Legendary Knight Critias", LEGENDARY_KNIGHT),
    ("Legendary Knight Hermos", LEGENDARY_KNIGHT),
    ("Legendary Knight Timaeus", LEGENDARY_KNIGHT),
];

/// Once as long as it's out, whoever attacks it loses all attack points for this fight.
const LEGENDARY_KNIGHT: Rules = Rules {
    fits: |moment| matches!(moment, Moment::Compared { .. }),
    power: Some(Effect {
        can_use: |duel, by| {
            let is_new = by.spot.and_then(|spot| duel.state(spot)).is_some_and(|state| !state.is_spent);
            let attacker = duel.fight().filter(|fight| fight.target.map(|target| target.spot) == by.spot).map(|fight| fight.attacker.spot);
            let is_attacked = matches!(by.moment, Some(Moment::Compared { .. })) && attacker.is_some_and(|spot| spot.side != by.user);
            is_new && is_attacked && attacker.is_some_and(|spot| duel.allows(Act::Target(spot, by.card)))
        },
        is_quick: true,
        run: |duel, by| {
            if let Some(state) = duel.own_state(by) {
                state.is_spent = true;
            }
            duel.void_attack();
        },
        ..EFFECT
    }),
    ..NOTHING
};

/// The other player's monster that just attacked.
fn attacker(by: &Use) -> Option<Spot> {
    fighting(by).filter(|spot| spot.side != by.user && !matches!(by.moment, Some(Moment::Met { .. })))
}

fn is_attacked(duel: &Duel, by: &Use) -> bool {
    attacker(by).is_some_and(|spot| duel.allows(Act::Target(spot, by.card)))
}

/// Whoever's monster is attacking, also when it met its target already.
fn fighting(by: &Use) -> Option<Spot> {
    match by.moment {
        Some(Moment::Attack { attacker, .. } | Moment::Met { attacker, .. }) => Some(attacker),
        _ => None,
    }
}

fn strongest_attackers(duel: &Duel, side: Side) -> Vec<Spot> {
    let attackers: Vec<Spot> = duel.monsters().filter(|&spot| duel.is_face_up(spot) && is_attacking(duel, spot, side)).collect();
    let most = attackers.iter().map(|&spot| duel.stats(spot).attack).max();
    attackers.into_iter().filter(|&spot| Some(duel.stats(spot).attack) == most).collect()
}

fn face_up_opponents(duel: &Duel, by: &Use) -> Vec<Spot> {
    duel.monsters().filter(|&spot| spot.side != by.user && duel.is_face_up(spot)).collect()
}

fn is_attacking(duel: &Duel, spot: Spot, side: Side) -> bool {
    spot.side == side && duel.monster(spot).is_some_and(|monster| monster.position.is_attack())
}
