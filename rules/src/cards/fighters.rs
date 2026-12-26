use super::Cards;
use crate::card::{Attribute, Race};
use crate::duel::{Duel, Position};
use crate::effect::{Cost, Effect, Targets, EFFECT};
use crate::fighting::{Fighter, Fighting, PLAIN};
use crate::rules::{on_flip, Act, Duty, Rules, NOTHING};
use crate::table::Spot;
use crate::worth::Change;

/// Monsters with something special about how they fight.
pub const CARDS: Cards = &[
    ("Goblin Black Ops", goes_past_monsters()),
    ("Gear Golem the Moving Fortress", goes_past_monsters()),
    ("Jinzo - Returner", goes_past_monsters()),
    ("Sonic Shooter", goes_past_monsters()),
    ("Submarineroid", goes_past_monsters()),
    ("Wattgiraffe", goes_past_monsters()),
    (
        "Drillago",
        fights(Fighting {
            directly: |duel, me| {
                let lets_it_pass = |spot| matches!(duel.attribute(spot), Attribute::Water | Attribute::Fire | Attribute::Earth);
                duel.monsters().filter(|&spot| spot.side != me.side && duel.is_face_up(spot)).all(lets_it_pass)
            },
            ..PLAIN
        }),
    ),
    ("Chthonian Emperor Dragon", fights(Fighting { attacks: 2, ..PLAIN })),
    ("Dark Driceratops", fights(Fighting { pierces: true, ..PLAIN })),
    ("Panther Warrior", fights(Fighting { cost: Cost::Tribute(1, |_, by, spot| by.spot != Some(spot)), ..PLAIN })),
    (
        "Insect Soldiers of the Sky",
        fights(Fighting {
            against: |duel, me, other| {
                let is_stronger = me.is_attacker && duel.attribute(other.spot) == Attribute::Wind;
                if is_stronger {
                    Change::Add(1000, 0)
                } else {
                    Change::Nothing
                }
            },
            ..PLAIN
        }),
    ),
    (
        "Kinetic Soldier",
        fights(Fighting {
            against: |duel, _, other| {
                let is_stronger = duel.race(other.spot) == Race::Warrior;
                if is_stronger {
                    Change::Add(2000, 2000)
                } else {
                    Change::Nothing
                }
            },
            ..PLAIN
        }),
    ),
    (
        "Exxod, Master of The Guard",
        fights(Fighting {
            against: |duel, me, other| {
                let is_weaker = !me.is_attacker && duel.attribute(other.spot) == Attribute::Light;
                if is_weaker {
                    Change::HalveDefense
                } else {
                    Change::Nothing
                }
            },
            ..PLAIN
        }),
    ),
    (
        "Obnoxious Celtic Guard",
        fights(Fighting {
            result: |_, me, other| {
                if other.attack >= 1900 {
                    me.is_beaten = false;
                }
            },
            ..PLAIN
        }),
    ),
    (
        "Rocket Warrior",
        fights(Fighting {
            result: |duel, me, other| {
                if me.is_attacker {
                    (me.is_beaten, me.damage) = (false, 0);
                    duel.mark(&me.as_use(), other.spot, Change::Add(-500, 0));
                }
            },
            ..PLAIN
        }),
    ),
    (
        "Genex Ally Duradark",
        fights(Fighting {
            result: |duel, me, other| other.is_doomed |= me.is_attacker && duel.attribute(other.spot) == Attribute::Dark,
            ..PLAIN
        }),
    ),
    (
        "Zombyra the Dark",
        Rules {
            forbids: Some(|duel, me, act| act == Act::Attack(me) && !duel[me.side.other()].has_monsters()),
            ..fights(Fighting {
                after_damage: |duel, me, other| {
                    if other.is_beaten && duel.is_still_there(me) {
                        duel.mark_for_good(&me.as_use(), me.spot, Change::Add(-200, 0));
                    }
                },
                ..PLAIN
            })
        },
    ),
    (
        "Dark Jeroid",
        Rules {
            fighting: Fighting { at_the_end: weaken_winner, ..PLAIN },
            ..on_flip(Effect {
                target: Targets::OnTable(|duel, by, spot| spot.side != by.user && is_machine(duel, spot)),
                run: |duel, by| {
                    if let Some(target) = duel.target(by).filter(|&target| target.side != by.user && is_machine(duel, target)) {
                        duel.take_control_for_turns(by, target, if by.user == duel.active() { 2 } else { 1 });
                    }
                },
                ..EFFECT
            })
        },
    ),
    ("Swordsman from a Foreign Land", fights(DOOMS_TARGET)),
    ("Cyber Dragon Zwei", fights(DOOMS_TARGET)),
    (
        "Steel Scorpion",
        fights(Fighting {
            after_damage: |duel, me, other| {
                if !me.is_attacker && duel.is_still_there(other) && duel.race(other.spot) != Race::Machine {
                    duel.doom_after_turns(other.spot, 3);
                }
            },
            ..PLAIN
        }),
    ),
    (
        "Big Shield Gardna",
        Rules {
            turns_away: true,
            ..fights(Fighting {
                afterwards: |duel, me| {
                    if !me.is_attacker && me.is_defending && duel.is_defending(me.spot) {
                        duel.change_position(me.spot);
                    }
                },
                ..PLAIN
            })
        },
    ),
    (
        "Harpie Lady 3",
        fights(Fighting {
            after_damage: |duel, me, other| {
                if !me.is_attacker && duel.is_still_there(other) && duel.race(other.spot) != Race::Zombie {
                    duel.mark_for_turns(&me.as_use(), other.spot, Change::NoAttack, 2);
                }
            },
            ..PLAIN
        }),
    ),
    (
        "Goblin Elite Attack Force",
        Rules {
            battle_end: Some(Duty {
                order: 1,
                in_graveyard: false,
                run: |duel, by| {
                    let Some(spot) = by.spot.filter(|&spot| duel.works(spot)) else { return };
                    let attacks = duel.monster(spot).is_some_and(|monster| monster.position == Position::Attack);
                    if attacks && duel.state(spot).is_some_and(|state| state.has_fought) {
                        duel.change_position(spot);
                        duel.mark_for_turns(by, spot, Change::NoTurning, 2);
                    }
                },
            }),
            ..NOTHING
        },
    ),
];

const DOOMS_TARGET: Fighting = Fighting {
    after_damage: |duel, me, other| {
        if me.is_attacker && duel.is_still_there(other) {
            duel.doom_after_turns(other.spot, 5);
        }
    },
    ..PLAIN
};

pub const fn fights(fighting: Fighting) -> Rules {
    Rules { fighting, ..NOTHING }
}

const fn goes_past_monsters() -> Rules {
    fights(Fighting { directly: |_, _| true, ..PLAIN })
}

/// Whoever beats this card loses strength for good.
pub fn weaken_winner(duel: &mut Duel, me: &Fighter, other: &Fighter) {
    if me.is_beaten && duel.is_still_there(other) {
        duel.mark_for_good(&me.as_use(), other.spot, Change::Add(-500, -500));
    }
}

fn is_machine(duel: &Duel, spot: Spot) -> bool {
    duel.monster(spot).is_some() && duel.is_face_up(spot) && duel.race(spot) == Race::Machine
}
