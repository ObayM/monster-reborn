use super::destroying::is_set_monster;
use super::{duty, was_flipped, works_in_own_turn, Cards};
use crate::duel::{Duel, Phase};
use crate::effect::{on_flip, used, Act, Cost, Effect, Rules, Targets, Use, EFFECT, NOTHING};
use crate::table::Spot;

/// Cards that their player can use in a standby phase.
pub const CARDS: Cards = &[
    (
        "Milla the Temporal Magician",
        Rules {
            power: Some(Effect {
                in_standby: true,
                once_a_turn: true,
                can_use: |duel, by| by.user == duel.active(),
                target: Targets::OnTable(|duel, by, spot| spot.side != by.user && !duel.is_face_up(spot)),
                run: |duel, by| {
                    if let Some(target) = duel.target(by) {
                        duel.show(|spot| spot == target);
                    }
                },
                ..EFFECT
            }),
            standby: duty(10, offer),
            ..NOTHING
        },
    ),
    (
        "Blast Juggler",
        Rules {
            power: Some(Effect {
                in_standby: true,
                can_use: |duel, by| by.user == duel.active() && by.spot.is_some_and(|spot| duel.can_tribute(spot)),
                cost: TRIBUTE_ITSELF,
                target: Targets::Each(&[is_weak, is_weak]),
                run: |duel, by| {
                    let mut targets = duel.all_targets(by);
                    targets.retain(|&target| is_weak(duel, by, target) && duel.allows(Act::Target(target, by.card)));
                    duel.destroy(&targets);
                },
                ..EFFECT
            }),
            standby: duty(11, offer),
            ..NOTHING
        },
    ),
    (
        "Inspection",
        Rules {
            power: Some(Effect {
                in_standby: true,
                can_use: |duel, by| by.user != duel.active() && !duel[by.user.other()].hand.is_empty(),
                cost: Cost::Life(500),
                run: |duel, by| {
                    if duel.is_there(by) {
                        duel.random_in_hand(by.user.other());
                        duel[by.user.other()].shuffle_hand = true;
                    }
                },
                ..EFFECT
            }),
            standby: duty(24, offer_only_this),
            // it costs nothing yet, but it has to be affordable
            ..used(Effect { can_use: |duel, by| duel.can_pay(by, Cost::Life(500)), ..EFFECT })
        },
    ),
    (
        "Curse of Fiend",
        Rules {
            standby: duty(25, |duel, by| {
                if by.user == duel.active() {
                    offer_only_this(duel, by);
                }
            }),
            ..used(Effect {
                in_standby: true,
                can_use: |duel, _| duel.monsters().next().is_some(),
                run: |duel, by| {
                    let mut monsters: Vec<Spot> = duel.monsters().collect();
                    monsters.sort_by_key(|spot| spot.side != by.user);
                    for spot in monsters.into_iter().filter(|&spot| !duel.ignores_spells(spot)).collect::<Vec<_>>() {
                        if is_set_monster(duel, spot) {
                            duel.flip_to_attack(spot);
                        } else {
                            duel.change_position(spot);
                        }
                        duel.lock_position(spot);
                    }
                },
                ..EFFECT
            })
        },
    ),
    (
        "Jigen Bakudan",
        Rules {
            standby: duty(13, |duel, by| {
                if works_in_own_turn(duel, by).is_some() {
                    duel.queue(Use { effect: &BLOW_UP, is_power: true, ..by.clone() });
                }
            }),
            ..on_flip(Effect {
                can_use: |duel, by| by.user != duel.active() || duel.phase() != Phase::Standby,
                run: |duel, by| {
                    if let Some(spot) = by.spot.filter(|_| duel.is_there(by)) {
                        duel.count(spot, by.user);
                    }
                },
                ..EFFECT
            })
        },
    ),
];

const TRIBUTE_ITSELF: Cost = Cost::Other(|duel, by| by.spot.into_iter().for_each(|spot| duel.tribute(spot)));

const BLOW_UP: Effect = Effect {
    can_use: |duel, by| by.spot.is_some_and(|spot| duel.can_tribute(spot) && was_flipped(duel, spot)),
    cost: TRIBUTE_ITSELF,
    run: |duel, by| {
        let monsters: Vec<Spot> = duel.monsters().filter(|spot| spot.side == by.user).collect();
        let attack: u32 = monsters.iter().map(|&spot| duel.stats(spot).attack as u32).sum();
        duel.destroy(&monsters);
        duel.damage(by.user.other(), attack.div_ceil(2) as u16);
    },
    ..EFFECT
};

fn is_weak(duel: &Duel, by: &Use, spot: Spot) -> bool {
    by.spot != Some(spot) && duel.monster(spot).is_some() && duel.is_face_up(spot) && duel.stats(spot).attack <= 1000
}

/// Asks the card's player whether to use it now, and the same for the next one like it.
fn offer(duel: &mut Duel, by: &Use) {
    ask_to_use(duel, by, false);
}

/// If they don't want to use this one they aren't asked about the others.
fn offer_only_this(duel: &mut Duel, by: &Use) {
    ask_to_use(duel, by, true);
}

fn ask_to_use(duel: &mut Duel, by: &Use, is_last: bool) {
    let Some(spot) = by.spot.filter(|&spot| duel.usable(by.user, spot).is_some()) else { return };
    duel.ask_yes_or_no(by.user, by, move |duel, by, yes| {
        if yes {
            duel.use_card(by.user, spot);
            duel.go_on_with_duty();
        } else if is_last {
            duel.skip_other_duties();
        }
    });
}
