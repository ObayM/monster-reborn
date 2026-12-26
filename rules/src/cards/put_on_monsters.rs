//! Monsters (and a mask) that end up on other monsters like equip cards.
use super::equips::{anyone, equip, PUT_ON};
use super::names::is_named;
use super::own_summons::{anything, can_take, comes_out_for, comes_out_paying, take_from_graveyard};
use super::Cards;
use crate::card::{Attribute, Card, Race};
use crate::duel::Duel;
use crate::effect::{Cost, Duty, Effect, Equip, Moment, On, Rules, Targets, Use, EFFECT, NOTHING};
use crate::fighting::{Fighting, PLAIN};
use crate::table::Spot;
use crate::worth::Change;

pub const CARDS: Cards = &[
    (
        "Kiseitai",
        Rules {
            as_equip: Some(&Rules {
                standby: Some(Duty {
                    order: 17,
                    in_graveyard: false,
                    run: |duel, by| {
                        if let Some(monster) = carrier_in_opponents_turn(duel, by) {
                            duel.gain_life(by.user, duel.stats(monster).attack.div_ceil(2));
                        }
                    },
                }),
                ..STAYS_ON
            }),
            ..CLINGS_TO_ATTACKER
        },
    ),
    (
        "Blast Sphere",
        Rules {
            as_equip: Some(&Rules { standby: Some(Duty { order: 18, in_graveyard: false, run: blow_up }), ..STAYS_ON }),
            ..CLINGS_TO_ATTACKER
        },
    ),
    (
        "Maiden of Macabre",
        Rules {
            fighting: Fighting {
                at_the_end: |duel, me, other| {
                    if other.is_beaten && duel.is_still_there(me) {
                        duel.remember(me.spot, other.card);
                    }
                },
                ..PLAIN
            },
            battle_end: Some(Duty { order: 10, in_graveyard: false, run: collect_beaten }),
            as_equip: Some(&Rules {
                equip: Some(Equip { fits: |_, _, _| false, sticks: true, change: |_, _, _| Change::Add(200, 0) }),
                ..NOTHING
            }),
            ..NOTHING
        },
    ),
    (
        "Beast of Gilfer",
        Rules {
            on: &[(
                On::Buried,
                Effect {
                    cost: Cost::Other(|duel, by| {
                        if !has_come_in_time(duel, by) || !has_room(duel, by) {
                            duel.not_paid();
                        }
                    }),
                    target: Targets::UpTo(1, |duel, _, spot| duel.monster(spot).is_some() && duel.is_face_up(spot)),
                    run: come_back_on_target,
                    ..EFFECT
                },
            )],
            as_equip: Some(&Rules {
                equip: Some(Equip { fits: anyone, sticks: false, change: |_, _, _| Change::Add(-500, 0) }),
                ..NOTHING
            }),
            ..NOTHING
        },
    ),
    (
        "Cocoon of Evolution",
        Rules {
            from_hand: Some(Effect {
                can_use: |duel, by| {
                    let has_room = duel.free_zone(by.user).is_some() && duel.spell_room(by.user, by.card).is_some();
                    has_room && !duel[by.user].has_summoned
                },
                cost: Cost::Other(|duel, by| duel[by.user].has_summoned = true),
                target: Targets::OnTable(|duel, by, spot| spot.side == by.user && is_bare_moth(duel, by.card, spot)),
                ..PUT_ON
            }),
            as_equip: Some(&Rules {
                equip: Some(Equip {
                    fits: |duel, from, spot| spot.side == from.side && duel.card_at(from).is_some_and(|own| is_bare_moth(duel, own, spot)),
                    sticks: true,
                    change: |_, _, _| Change::Base(0, 2000),
                }),
                end: Some(Duty {
                    order: 3,
                    in_graveyard: false,
                    run: |duel, by| {
                        let counts = by.user == duel.active() && by.spot.is_some_and(|spot| duel.works(spot));
                        if let Some(state) = duel.own_state(by).filter(|_| counts) {
                            state.turns += 1;
                        }
                    },
                }),
                ..NOTHING
            }),
            ..NOTHING
        },
    ),
    (
        "Dark Necrofear",
        Rules {
            end: Some(Duty {
                order: 18,
                in_graveyard: true,
                run: |duel, by| {
                    if duel.lost_monsters().contains(&by.card) {
                        duel.queue(Use::new(by.card, by.user, None, &TAKES_OVER));
                    }
                },
            }),
            as_equip: Some(&Rules {
                equip: Some(Equip {
                    fits: |_, from, spot| spot.side != from.side,
                    sticks: true,
                    change: |_, from, _| Change::Control(from.side),
                }),
                ..NOTHING
            }),
            ..comes_out_paying(
                |duel, by| can_take(duel, by, 3, is_fiend),
                |duel, by, position| take_from_graveyard(duel, by, position, 3, is_fiend),
            )
        },
    ),
    (
        "Masked Beast Des Gardius",
        Rules {
            on: &[(
                On::LeftTable,
                Effect {
                    can_use: |duel, by| mask_in_deck(duel, by).is_some(),
                    target: Targets::OnTable(|duel, _, spot| duel.monster(spot).is_some() && duel.is_face_up(spot)),
                    run: put_mask_on,
                    ..EFFECT
                },
            )],
            ..comes_out_for(&[
                |duel, _, spot| ["Grand Tiki Elder", "Melchid the Four-Face Beast"].iter().any(|name| is_named(duel, spot, name)),
                anything,
            ])
        },
    ),
    (
        "The Mask of Remnants",
        Rules {
            activate: Some(Effect {
                run: |duel, by| {
                    if let Some(spot) = by.spot.filter(|_| duel.is_there(by)) {
                        duel.return_to_deck(&[spot]);
                        duel.shuffle_deck(by.user);
                    }
                },
                ..EFFECT
            }),
            ..equip(anyone, |duel, from, _| match duel.state(from).and_then(|state| state.put_on) {
                Some(side) => Change::Control(side.other()),
                None => Change::Nothing,
            })
        },
    ),
];

/// A card that isn't for any monster but stays on the one it's on.
const STAYS_ON: Rules = Rules { equip: Some(Equip { fits: |_, _, _| false, sticks: true, change: |_, _, _| Change::Nothing }), ..NOTHING };

/// A face-up Petit Moth in no other cocoon than this one.
fn is_bare_moth(duel: &Duel, cocoon: Card, spot: Spot) -> bool {
    let is_other = |equip| is_named(duel, equip, "Cocoon of Evolution") && duel.card_at(equip) != Some(cocoon);
    duel.is_face_up(spot) && is_named(duel, spot, "Petit Moth") && !duel.equips(spot).any(is_other)
}

/// When it's attacked face down it breaks off the fight and sticks to the attacker.
const CLINGS_TO_ATTACKER: Rules = Rules {
    on: &[(
        On::Attacked,
        Effect {
            can_use: |duel, by| duel.fight().is_some_and(|fight| fight.was_set) && by.spot.is_some_and(|own| duel.is_defending(own)),
            always_runs: true,
            run: |duel, by| {
                let Some(attacker) = duel.fight().map(|fight| fight.attacker.spot) else { return };
                if let Some(own) = by.spot.filter(|_| duel.is_there(by)) {
                    if !duel.put_on(by, by.card, attacker) {
                        duel.destroy(&[own]);
                    }
                }
                duel.break_off_fight();
            },
            ..EFFECT
        },
    )],
    ..NOTHING
};

fn carrier_in_opponents_turn(duel: &Duel, by: &Use) -> Option<Spot> {
    let own = by.spot.filter(|&own| by.user != duel.active() && duel.works(own))?;
    duel.equipped(own)
}

fn blow_up(duel: &mut Duel, by: &Use) {
    let Some(monster) = carrier_in_opponents_turn(duel, by) else { return };
    if duel.ignores_spells(monster) {
        return by.spot.into_iter().for_each(|sphere| duel.destroy(&[sphere]));
    }
    let attack = duel.stats(monster).attack;
    duel.destroy(&[monster]);
    duel.damage(by.user.other(), attack);
}

/// One after another they come out of the graveyard, but only behind the first one that can.
fn collect_beaten(duel: &mut Duel, by: &Use) {
    let Some(own) = by.spot else { return };
    while let Some(beaten) = duel.remembered(own) {
        if !duel[beaten.owner].graveyard.contains(&beaten) || !duel.put_on(by, beaten, own) {
            return;
        }
        duel.forget(own, beaten);
    }
}

fn has_come_in_time(duel: &Duel, by: &Use) -> bool {
    let is_thrown = |moment: &Moment| matches!(moment, Moment::Discarded(_) | Moment::DiscardedFromDeck(_) | Moment::ThrownAway);
    duel.has_just_left(by.card) || duel.moments().iter().any(is_thrown)
}

fn has_room(duel: &Duel, by: &Use) -> bool {
    duel[by.user].spells.iter().any(Option::is_none)
}

fn come_back_on_target(duel: &mut Duel, by: &Use) {
    let Some(monster) = duel.target(by).filter(|&spot| duel.is_face_up(spot)) else { return };
    if duel[by.user].graveyard.contains(&by.card) {
        duel.put_on(by, by.card, monster);
    }
}

const TAKES_OVER: Effect = Effect {
    can_use: has_room,
    target: Targets::OnTable(|duel, by, spot| spot.side != by.user && duel.monster(spot).is_some() && duel.is_face_up(spot)),
    run: |duel, by| {
        if duel.target(by).is_some_and(|spot| spot.side != by.user) {
            come_back_on_target(duel, by);
        }
    },
    ..EFFECT
};

fn is_fiend(_: &Duel, _: &Use, race: Race, _: Attribute) -> bool {
    race == Race::Fiend
}

fn mask_in_deck(duel: &Duel, by: &Use) -> Option<Card> {
    duel[by.user].deck.iter().copied().find(|&card| duel.name(card) == "The Mask of Remnants")
}

/// Without room or the monster the mask goes to the graveyard.
fn put_mask_on(duel: &mut Duel, by: &Use) {
    if let Some(mask) = mask_in_deck(duel, by) {
        let monster = duel.target(by).filter(|&spot| duel.is_face_up(spot));
        if !monster.is_some_and(|monster| duel.put_on(by, mask, monster)) {
            duel.deck_to_graveyard(by.user, mask);
        }
    }
    duel.shuffle_deck(by.user);
}
