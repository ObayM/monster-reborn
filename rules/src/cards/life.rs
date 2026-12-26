use crate::card::Kind;
use crate::duel::{Duel, Event};
use crate::effect::{on_flip, used, Act, Cost, Duty, Effect, Moment, On, Rules, Settling, Targets, EFFECT, NOTHING};
use crate::table::Spot;
use super::Cards;
use super::destroying::is_set_monster;
use super::names::{copies_in_graveyard, has_effect};

pub const CARDS: Cards = &[
    ("Mooyan Curry", used(Effect { target: Targets::Player, ..heal::<200>() })),
    ("Blue Medicine", used(heal::<400>())),
    ("Red Medicine", used(heal::<500>())),
    ("Goblin's Secret Remedy", used(heal::<600>())),
    ("Soul of the Pure", used(heal::<800>())),
    ("Dian Keto the Cure Master", used(heal::<1000>())),
    (
        "Rain of Mercy",
        used(Effect {
            run: |duel, by| {
                duel.gain_life(by.user, 1000);
                duel.gain_life(by.user.other(), 1000);
            },
            ..EFFECT
        }),
    ),
    ("Gift of The Mystical Elf", used(Effect { run: |duel, by| duel.gain_life(by.user, duel.monsters().count() as u16 * 300), ..EFFECT })),
    (
        "Sebek's Blessing",
        Rules {
            fits: |moment| matches!(moment, Moment::BattleDamage(_)),
            ..used(Effect {
                can_use: |duel, by| {
                    let is_hit = matches!(by.moment, Some(Moment::BattleDamage(_)));
                    let attacker = duel.fight().filter(|fight| fight.target.is_none()).map(|fight| fight.attacker.spot);
                    let fits = |spot: Spot| spot.side == by.user && duel.card_at(spot).is_some() && duel.allows(Act::Target(spot, by.card));
                    is_hit && attacker.is_some_and(fits)
                },
                run: |duel, by| {
                    let damage = duel.fight().map_or(0, |fight| fight.direct_damage);
                    duel.gain_life(by.user, damage);
                },
                ..EFFECT
            })
        },
    ),
    ("Hysteric Fairy", Rules { power: Some(Effect { cost: ANY_TWO, run: |duel, by| duel.gain_life(by.user, 1000), ..EFFECT }), ..NOTHING }),
    (
        "Restructer Revolution",
        used(Effect {
            can_use: |duel, by| !duel[by.user.other()].hand.is_empty(),
            target: Targets::Opponent,
            run: |duel, by| duel.damage(by.player, duel[by.player].hand.len() as u16 * 200),
            ..EFFECT
        }),
    ),
    (
        "Coffin Seller",
        Rules {
            watches: Some(|duel, from, event| {
                if let Event::Buried { card } = event {
                    duel.count(from, card.owner);
                }
            }),
            settles: Some(Settling {
                order: 3,
                run: |duel, by| {
                    let Some(counts) = duel.take_count(by) else { return false };
                    for side in [duel.active(), duel.active().other()] {
                        duel.damage(side, counts[side as usize] as u16 * 300);
                    }
                    true
                },
            }),
            ..used(EFFECT)
        },
    ),
    (
        "Rapid-Fire Magician",
        Rules {
            watches: Some(|duel, own, event| {
                if matches!(event, Event::GainedLife { side, .. } if side == own.side) {
                    duel.count(own, own.side);
                }
            }),
            settles: Some(Settling {
                order: 4,
                run: |duel, by| {
                    let Some([a, b]) = duel.take_count(by) else { return false };
                    duel.damage(by.user.other(), (a + b) as u16 * 500);
                    true
                },
            }),
            ..NOTHING
        },
    ),
    (
        "Ameba",
        Rules {
            watches: Some(|duel, own, event| {
                if is_first_given_away(duel, own, event) {
                    duel.damage(own.side, 2000);
                }
            }),
            ..NOTHING
        },
    ),
    (
        "Griggle",
        Rules {
            watches: Some(|duel, own, event| {
                if is_first_given_away(duel, own, event) {
                    duel.gain_life(own.side.other(), 3000);
                }
            }),
            ..NOTHING
        },
    ),
    ("Type Zero Magic Crusher", Rules { power: Some(CRUSH_SPELL), ..used(Effect { cost: Cost::PowerNow, ..CRUSH_SPELL }) }),
    (
        "Numinous Healer",
        Rules {
            fits: |moment| matches!(moment, Moment::Damage(_) | Moment::BattleDamage(_)),
            ..used(Effect {
                can_use: |_, by| matches!(by.moment, Some(Moment::Damage(side) | Moment::BattleDamage(side)) if side == by.user),
                run: |duel, by| {
                    duel.gain_life(by.user, 1000);
                    (0..copies_in_graveyard(duel, by)).for_each(|_| duel.gain_life(by.user, 500));
                },
                ..EFFECT
            })
        },
    ),
    (
        "The Immortal of Thunder",
        Rules {
            on: &[(On::LeftTable, Effect { can_use: |_, by| by.was_spent, run: |duel, by| duel.lose_life(by.user, 5000), ..EFFECT })],
            ..on_flip(Effect {
                cost: Cost::Other(|duel, by| {
                    if let Some(state) = duel.own_state(by) {
                        state.is_spent = true;
                    }
                }),
                run: |duel, by| duel.gain_life(by.user, 3000),
                ..EFFECT
            })
        },
    ),
    ("Chain Energy", Rules { hand_toll: 500, ..used(EFFECT) }),
    (
        "White Magician Pikeru",
        Rules {
            standby: Some(Duty {
                order: 5,
                in_graveyard: false,
                run: |duel, by| {
                    if by.user == duel.active() && by.spot.is_some_and(|spot| duel.works(spot)) {
                        duel.gain_life(by.user, 800);
                    }
                },
            }),
            ..NOTHING
        },
    ),
    ("Sparks", used(burn::<200>())),
    ("Raimei", used(burn::<300>())),
    ("Hinotama", used(burn::<500>())),
    ("Final Flame", used(burn::<600>())),
    ("Ookazi", used(burn::<800>())),
    (
        "Tremendous Fire",
        used(Effect {
            run: |duel, by| {
                duel.damage(by.user.other(), 1000);
                duel.damage(by.user, 500);
            },
            ..EFFECT
        }),
    ),
    (
        "Just Desserts",
        used(Effect {
            run: |duel, by| {
                let monsters = duel.monsters().filter(|spot| spot.side != by.user).count();
                duel.damage(by.user.other(), monsters as u16 * 500);
            },
            ..EFFECT
        }),
    ),
    (
        "Bowganian",
        on_flip(Effect {
            run: |duel, by| {
                let spells = duel.spells().filter(|spot| spot.side != by.user).count();
                duel.damage(by.user.other(), spells as u16 * 500);
            },
            ..EFFECT
        }),
    ),
    (
        "Needle Ball",
        on_flip(Effect {
            can_use: |duel, by| duel[by.user].life > 2000,
            cost: Cost::Offer(&Cost::Life(2000)),
            run: |duel, by| duel.damage(by.user.other(), 1000),
            ..EFFECT
        }),
    ),
    (
        "Ring of Destruction",
        used(Effect {
            target: Targets::OnTable(|duel, _, spot| duel.monster(spot).is_some() && duel.is_face_up(spot)),
            run: |duel, by| {
                let Some(target) = duel.target(by).filter(|&target| duel.is_face_up(target)) else { return };
                let attack = duel.stats(target).attack;
                duel.together(|duel| {
                    duel.destroy(&[target]);
                    duel.damage(by.user.other(), attack);
                    duel.lose_life(by.user, attack);
                    duel.happened(Moment::Damage(target.side));
                });
            },
            ..EFFECT
        }),
    ),
    (
        "Ceasefire",
        used(Effect {
            can_use: |duel, _| duel.monsters().any(|spot| is_set_monster(duel, spot) || shows_effect(duel, spot)),
            run: |duel, by| {
                for side in [by.user.other(), by.user] {
                    let set: Vec<Spot> = duel.monsters().filter(|&spot| spot.side == side && is_set_monster(duel, spot)).collect();
                    set.into_iter().for_each(|spot| duel.turn_up_as_it_lies(spot));
                }
                let monsters = duel.monsters().filter(|&spot| shows_effect(duel, spot)).count();
                duel.damage(by.user.other(), monsters as u16 * 500);
            },
            ..EFFECT
        }),
    ),
    ("Cannon Soldier", Rules { power: Some(Effect { cost: ANY, run: |duel, by| duel.damage(by.user.other(), 500), ..EFFECT }), ..NOTHING }),
    (
        "Super Conductor Tyranno",
        Rules { power: Some(Effect { cost: ANY_TWO, run: |duel, by| duel.damage(by.user.other(), 1200), ..EFFECT }), ..NOTHING },
    ),
    (
        "Catapult Turtle",
        Rules {
            power: Some(Effect {
                cost: ANY,
                run: |duel, by| {
                    if let Some((_, stats)) = by.tributes.first() {
                        duel.damage(by.user.other(), stats.attack.div_ceil(2));
                    }
                },
                ..EFFECT
            }),
            ..NOTHING
        },
    ),
];

const CRUSH_SPELL: Effect = Effect {
    cost: Cost::DiscardOne(|duel, card| matches!(duel.kind(card), Kind::Spell(_))),
    run: |duel, by| {
        if duel.is_there(by) {
            duel.damage(by.user.other(), 500);
        }
    },
    ..EFFECT
};

const ANY: Cost = Cost::Tribute(1, |_, _, _| true);
const ANY_TWO: Cost = Cost::Tribute(2, |_, _, _| true);

const fn heal<const AMOUNT: u16>() -> Effect {
    Effect { target: Targets::User, run: |duel, by| duel.gain_life(by.player, AMOUNT), ..EFFECT }
}

const fn burn<const AMOUNT: u16>() -> Effect {
    Effect { target: Targets::Opponent, run: |duel, by| duel.damage(by.player, AMOUNT), ..EFFECT }
}

fn shows_effect(duel: &Duel, spot: Spot) -> bool {
    duel.is_face_up(spot) && duel.card_at(spot).is_some_and(|card| has_effect(duel, card))
}

/// Whether the monster that lies here now changes sides for the first time while it's face up.
fn is_first_given_away(duel: &mut Duel, own: Spot, event: Event) -> bool {
    let is_new_here = matches!(event, Event::ChangedSides { to, .. } if to == own);
    let Some(state) = duel.state_mut(own).filter(|state| is_new_here && !state.is_spent) else { return false };
    state.is_spent = true;
    true
}
