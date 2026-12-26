use super::Cards;
use crate::card::Race;
use crate::duel::{Duel, Side};
use crate::effect::{Cost, Effect, Moment, Targets, Use, EFFECT};
use crate::rules::{used, Act, Equip, Rules, NOTHING};
use crate::table::Spot;
use crate::worth::Change;

pub const CARDS: Cards = &[
    ("Rush Recklessly", boost(Effect { run: |duel, by| mark_target(duel, by, Change::Add(700, 0)), ..FACE_UP_MONSTER })),
    ("Reinforcements", boost(Effect { run: |duel, by| mark_target(duel, by, Change::Add(500, 0)), ..FACE_UP_MONSTER })),
    ("Castle Walls", boost(Effect { run: |duel, by| mark_target(duel, by, Change::Add(0, 500)), ..FACE_UP_MONSTER })),
    ("The Reliable Guardian", boost(Effect { run: |duel, by| mark_target(duel, by, Change::Add(0, 700)), ..FACE_UP_MONSTER })),
    ("Snake Fang", boost(Effect { run: |duel, by| mark_target(duel, by, Change::Add(0, -500)), ..FACE_UP_MONSTER })),
    (
        "Graceful Dice",
        boost(Effect {
            can_use: |duel, by| !face_up(duel, by.user).is_empty(),
            run: |duel, by| roll_for(duel, by, by.user, 100),
            ..EFFECT
        }),
    ),
    (
        "Skull Dice",
        boost(Effect {
            can_use: |duel, by| !face_up(duel, by.user.other()).is_empty(),
            run: |duel, by| roll_for(duel, by, by.user.other(), -100),
            ..EFFECT
        }),
    ),
    (
        "Deal of Phantom",
        boost(Effect {
            can_use: |duel, by| buried_monsters(duel, by) > 0,
            run: |duel, by| mark_target(duel, by, Change::Add(buried_monsters(duel, by) * 100, 0)),
            ..FACE_UP_MONSTER
        }),
    ),
    ("Reverse Trap", boost(Effect { run: |duel, _| duel.reverse_changes(), ..EFFECT })),
    (
        "Riryoku",
        Rules {
            tries_all: true,
            ..used(Effect {
                target: Targets::Each(&[face_up_monster, face_up_monster]),
                run: |duel, by| {
                    let targets: Vec<Spot> = duel.all_targets(by).into_iter().filter(|&spot| duel.is_face_up(spot)).collect();
                    if let [weakened, helped] = targets[..] {
                        let half = duel.stats(weakened).attack.div_ceil(2) as i32 / 5 * 5;
                        duel.mark(by, weakened, Change::Attack(half));
                        duel.mark(by, helped, Change::AddBase(half));
                    }
                },
                ..EFFECT
            })
        },
    ),
    (
        "Kunai with Chain",
        Rules {
            stays: true,
            equip: Some(Equip { fits: |_, own, spot| spot.side == own.side, sticks: true, change: |_, _, _| Change::Add(500, 0) }),
            ..boost(Effect {
                can_use: |duel, by| attacker(duel, by).is_some() || !own_monsters(duel, by).is_empty(),
                target: Targets::Ask(|duel, by| match (attacker(duel, by).is_some(), own_monsters(duel, by)) {
                    (true, own) if own.is_empty() => {}
                    (true, own) => {
                        duel.ask_option(by.user, by, 3, move |duel, by, option| {
                            duel.pick_option(option);
                            if option != ONLY_DEFENSE {
                                duel.ask_target_of(by, own.clone());
                            }
                        });
                    }
                    (false, own) => {
                        duel.pick_option(ONLY_EQUIP);
                        duel.ask_target_of(by, own);
                    }
                }),
                run: |duel, by| {
                    if let Some(spot) = attacker(duel, by).filter(|_| by.option != ONLY_EQUIP) {
                        duel.change_position(spot);
                    }
                    duel.equip(by);
                },
                ..EFFECT
            })
        },
    ),
    (
        "Shield & Sword",
        used(Effect {
            run: |duel, by| {
                let monsters = [Side::A, Side::B].map(|side| face_up(duel, side)).concat();
                monsters.into_iter().for_each(|spot| duel.mark(by, spot, Change::Swap));
            },
            ..EFFECT
        }),
    ),
    (
        "Limiter Removal",
        boost(Effect {
            can_use: |duel, by| !own_machines(duel, by).is_empty(),
            run: |duel, by| {
                for spot in own_machines(duel, by) {
                    let attack = duel.stats(spot).attack as i32;
                    duel.mark_and_doom(by, spot, Change::Attack(attack / 5 * 10));
                }
            },
            ..EFFECT
        }),
    ),
    (
        "Jurrac Tyrannus",
        Rules {
            power: Some(Effect {
                cost: Cost::Tribute(1, |_, by, spot| by.spot != Some(spot)),
                run: |duel, by| mark_itself(duel, by, Change::Add(700, 0)),
                ..EFFECT
            }),
            ..NOTHING
        },
    ),
    (
        "The Eye of Timaeus",
        Rules {
            power: Some(Effect {
                once_a_turn: true,
                run: |duel, by| {
                    if let Some(spot) = by.spot.filter(|_| duel.is_there(by)) {
                        duel.mark_and_doom(by, spot, Change::BaseAttack(duel.printed(by.card).attack as i32 * 2));
                    }
                },
                ..EFFECT
            }),
            ..NOTHING
        },
    ),
    (
        "The Claw of Hermos",
        Rules {
            power: Some(Effect {
                once_a_turn: true,
                run: |duel, by| {
                    duel.toss_coin(by.user, by, |duel, by, won| {
                        mark_itself(duel, by, if won { Change::DoubleSoFar } else { Change::HalveSoFar });
                    });
                },
                ..EFFECT
            }),
            ..NOTHING
        },
    ),
];

/// These also work in the middle of a fight.
const fn boost(effect: Effect) -> Rules {
    Rules { fits: |moment| matches!(moment, Moment::Met { .. }), ..used(effect) }
}

const FACE_UP_MONSTER: Effect = Effect { target: Targets::OnTable(face_up_monster), ..EFFECT };

pub fn face_up_monster(duel: &Duel, _: &Use, spot: Spot) -> bool {
    duel.monster(spot).is_some() && duel.is_face_up(spot)
}

/// What Kunai with Chain can do. The first is also what's left when there's nothing to equip it to.
const ONLY_DEFENSE: usize = 0;
const ONLY_EQUIP: usize = 1;

/// The other player's monster that's attacking.
fn attacker(duel: &Duel, by: &Use) -> Option<Spot> {
    let Some(Moment::Attack { attacker, .. }) = by.moment else { return None };
    let fits = attacker.side != by.user && duel.monster(attacker).is_some_and(|monster| monster.position.is_attack());
    (fits && duel.allows(Act::Target(attacker, by.card))).then_some(attacker)
}

fn own_monsters(duel: &Duel, by: &Use) -> Vec<Spot> {
    face_up(duel, by.user).into_iter().filter(|&spot| duel.allows(Act::Target(spot, by.card))).collect()
}

fn mark_target(duel: &mut Duel, by: &Use, change: Change) {
    if let Some(target) = duel.target(by).filter(|&target| duel.is_face_up(target)) {
        duel.mark(by, target, change);
    }
}

fn mark_itself(duel: &mut Duel, by: &Use, change: Change) {
    if let Some(spot) = by.spot.filter(|_| duel.is_there(by)) {
        duel.mark(by, spot, change);
    }
}

fn face_up(duel: &Duel, side: Side) -> Vec<Spot> {
    duel.monsters().filter(|&spot| spot.side == side && duel.is_face_up(spot)).collect()
}

fn own_machines(duel: &Duel, by: &Use) -> Vec<Spot> {
    face_up(duel, by.user).into_iter().filter(|&spot| duel.race(spot) == Race::Machine).collect()
}

/// Adds so much to a player's monsters for every point of a die.
fn roll_for(duel: &mut Duel, by: &Use, side: Side, points: i32) {
    let more = (duel.roll(6) as i32 + 1) * points;
    face_up(duel, side).into_iter().for_each(|spot| duel.mark(by, spot, Change::Add(more, more)));
}

fn buried_monsters(duel: &Duel, by: &Use) -> i32 {
    duel[by.user].graveyard.iter().filter(|&&card| duel.kind(card).is_monster()).count() as i32
}
