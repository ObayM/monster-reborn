use super::{duty, works_in_opponents_turn, works_in_own_turn, Cards};
use crate::card::{Card, Kind};
use crate::duel::{Duel, Side};
use crate::effect::{Cost, Effect, Target, Targets, Use, EFFECT};
use crate::leaving::Leaving;
use crate::rules::{used, Act, Duty, Rules, NOTHING};
use crate::table::{Spot, Zone};

/// Cards that do something in every standby phase.
pub const CARDS: Cards = &[
    ("Granadora", in_standby(3, |duel, by| heal_in_position(duel, by, false))),
    ("Dancing Fairy", in_standby(4, |duel, by| heal_in_position(duel, by, true))),
    (
        "Axe Dragonute",
        in_standby(2, |duel, by| {
            let Some(spot) = works_in_own_turn(duel, by).filter(|_| duel[by.user].occupied().count() == 1) else { return };
            if !duel.is_defending(spot) {
                duel.change_position(spot);
            }
            duel.lock_position(spot);
        }),
    ),
    (
        "Marie the Fallen One",
        Rules {
            standby: Some(Duty {
                order: 6,
                in_graveyard: true,
                run: |duel, by| {
                    if by.user != duel.active() {
                        return;
                    }
                    let copies =
                        duel[by.user].graveyard.iter().copied().filter(|card| card.id == by.card.id && duel.allows(Act::Use(*card)));
                    for copy in copies.collect::<Vec<_>>() {
                        duel.show_in_graveyard(copy);
                        duel.gain_life(by.user, 200);
                    }
                    duel.skip_other_duties();
                    duel.put_off(by.clone(), true, |_, _| {});
                },
            }),
            ..NOTHING
        },
    ),
    (
        "Graverobber's Retribution",
        lasting(7, |duel, by| {
            if works_in_own_turn(duel, by).is_some() {
                let removed = count_monsters(duel, &duel[by.user.other()].removed);
                duel.damage(by.user.other(), removed * 100);
            }
        }),
    ),
    (
        "Skull Archfiend of Lightning",
        Rules {
            end: duty(10, |duel, by| {
                if works_in_own_turn(duel, by).is_some() {
                    duel.queue(Use { effect: &GO_OVER, is_power: true, ..by.clone() });
                }
            }),
            ..in_standby(15, |duel, by| {
                if works_in_own_turn(duel, by).is_some() {
                    duel.damage(by.user, 300);
                }
            })
        },
    ),
    (
        "Mask of Dispel",
        Rules {
            goes_with: Leaving::ANY,
            standby: duty(8, |duel, by| {
                let tied = works_in_own_turn(duel, by).and_then(|spot| duel.state(spot)?.tied_to);
                if let Some(spell) = tied {
                    duel.damage(spell.side, 500);
                }
            }),
            ..used(Effect {
                target: Targets::OnTable(other_open_spell),
                always_runs: true,
                run: |duel, by| {
                    if let Some(target) = duel.target(by).filter(|&target| other_open_spell(duel, by, target)) {
                        duel.tie(by, target);
                    }
                },
                ..EFFECT
            })
        },
    ),
    ("Blind Destruction", lasting(12, roll_for_levels)),
    (
        "Burning Land",
        Rules {
            standby: duty(16, |duel, by| {
                if by.spot.is_some_and(|spot| duel.works(spot)) {
                    duel.damage(duel.active(), 500);
                }
            }),
            ..used(Effect {
                run: |duel, by| {
                    if duel.is_there(by) {
                        duel.destroy(&[Side::A, Side::B].map(|side| Spot { side, zone: Zone::Field }));
                    }
                },
                ..EFFECT
            })
        },
    ),
    (
        "Minor Goblin Official",
        Rules {
            standby: duty(19, |duel, by| {
                if works_in_opponents_turn(duel, by) {
                    duel.damage(by.user.other(), 500);
                }
            }),
            ..used(Effect { can_use: |duel, by| duel[by.user.other()].life <= 3000, ..EFFECT })
        },
    ),
    (
        "The Eye of Truth",
        Rules {
            shows_hand: Some(|_, from, side| side != from.side),
            ..lasting(21, |duel, by| {
                let has_spell = |hand: &[Card]| hand.iter().any(|&card| matches!(duel.kind(card), Kind::Spell(_)));
                if works_in_opponents_turn(duel, by) && has_spell(&duel[by.user.other()].hand) {
                    duel.gain_life(by.user.other(), 1000);
                }
            })
        },
    ),
];

const fn in_standby(order: u8, run: fn(&mut Duel, &Use)) -> Rules {
    Rules { standby: duty(order, run), ..NOTHING }
}

const fn lasting(order: u8, run: fn(&mut Duel, &Use)) -> Rules {
    Rules { standby: duty(order, run), ..used(EFFECT) }
}

/// Also a monster that lies among the spells.
fn other_open_spell(duel: &Duel, by: &Use, spot: Spot) -> bool {
    let is_trap = duel.card_at(spot).is_some_and(|card| matches!(duel.kind(card), Kind::Trap(_)));
    by.spot != Some(spot) && duel.spell(spot).is_some_and(|spell| spell.face_up) && !is_trap
}

fn heal_in_position(duel: &mut Duel, by: &Use, in_defense: bool) {
    if works_in_own_turn(duel, by).is_some_and(|spot| duel.is_defending(spot) == in_defense) {
        duel.gain_life(by.user, 1000);
    }
}

fn count_monsters(duel: &Duel, cards: &[Card]) -> u16 {
    cards.iter().filter(|&&card| duel.kind(card).is_monster()).count() as u16
}

fn roll_for_levels(duel: &mut Duel, by: &Use) {
    if works_in_own_turn(duel, by).is_none() || !duel.monsters().any(|spot| duel.is_face_up(spot)) {
        return;
    }
    let rolled = duel.roll(6) as u8 + 1;
    let is_hit = |&spot: &Spot| duel.is_face_up(spot) && duel.monster(spot).is_some_and(|it| duel.printed(it.card).level.min(6) == rolled);
    let hit: Vec<Spot> = duel.monsters().filter(is_hit).collect();
    let hit_before = duel.put_off_spots();
    if !hit_before.is_empty() {
        duel.leave_unanswered();
    }
    let is_new = hit.iter().any(|spot| !hit_before.contains(spot));
    let targets = hit.into_iter().filter_map(|spot| Some(Target { card: duel.card_at(spot)?, spot: Some(spot) })).collect();
    duel.put_off(Use { targets, ..by.clone() }, is_new, |duel, by| duel.destroy(&duel.all_targets(by)));
}

const GO_OVER: Effect = Effect {
    can_use: |duel, by| duel[by.user].life > 500 && duel.free_zone(by.user.other()).is_some(),
    cost: Cost::Offer(&Cost::Life(500)),
    always_runs: true,
    run: |duel, by| {
        let to = duel.free_zone(by.user.other()).map(|zone| Spot::monster(by.user.other(), zone));
        if let (Some(from), Some(to), true) = (by.spot, to, duel.is_there(by)) {
            duel.give_away(by, from, to);
        }
    },
    ..EFFECT
};
