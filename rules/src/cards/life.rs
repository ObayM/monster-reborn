use crate::duel::Event;
use crate::effect::{used, Cost, Duty, Effect, Rules, Settling, Targets, EFFECT, NOTHING};
use super::Cards;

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
    ("Hysteric Fairy", Rules { power: Some(Effect { cost: ANY_TWO, run: |duel, by| duel.gain_life(by.user, 1000), ..EFFECT }), ..NOTHING }),
    (
        "Restructer Revolution",
        used(Effect {
            can_use: |duel, by| !duel[by.user.other()].hand.is_empty(),
            run: |duel, by| duel.damage(by.user.other(), duel[by.user.other()].hand.len() as u16 * 200),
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

const ANY: Cost = Cost::Tribute(1, |_, _, _| true);
const ANY_TWO: Cost = Cost::Tribute(2, |_, _, _| true);

const fn heal<const AMOUNT: u16>() -> Effect {
    Effect { target: Targets::User, run: |duel, by| duel.gain_life(by.player, AMOUNT), ..EFFECT }
}

const fn burn<const AMOUNT: u16>() -> Effect {
    Effect { target: Targets::Opponent, run: |duel, by| duel.damage(by.player, AMOUNT), ..EFFECT }
}
