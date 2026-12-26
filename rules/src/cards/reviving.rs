//! Monsters that come back from the graveyard, and cards that wait for that.
use super::after_fights::starts;
use super::Cards;
use crate::card::Card;
use crate::duel::{Duel, Event, Phase, Position, Side};
use crate::effect::{Cost, Effect, How, Moment, Targets, Use, EFFECT};
use crate::fighting::{Fighting, PLAIN};
use crate::leaving::Leaving;
use crate::question::Choice;
use crate::rules::{used, Act, Duty, On, Rules, Settling, NOTHING};
use crate::table::Spot;

pub const CARDS: Cards = &[
    (
        "Revival Jam",
        starts(&[(
            On::BeatenInBattle,
            Effect {
                can_use: |duel, by| duel[by.user].life > 1000,
                cost: Cost::Other(|duel, by| {
                    if duel[by.user].life <= 1000 {
                        return duel.not_paid();
                    }
                    duel.ask_yes_or_no(by.user, by, |duel, by, yes| {
                        if yes {
                            duel.lose_life(by.user, 1000);
                            let turns = if by.user == duel.active() { 2 } else { 1 };
                            duel.do_later(by, Phase::Standby, turns, &COME_BACK);
                        }
                        duel.not_paid();
                    });
                }),
                ..EFFECT
            },
        )]),
    ),
    (
        "Brain Crusher",
        Rules {
            fighting: Fighting {
                at_the_end: |duel, me, other| {
                    if other.is_beaten {
                        let beaten = Use { targets: vec![other.card.into()], ..me.as_use() };
                        duel.do_later(&beaten, Phase::Battle, 0, &CALL_BEATEN);
                    }
                },
                ..PLAIN
            },
            ..NOTHING
        },
    ),
    (
        "The Shallow Grave",
        used(Effect {
            can_use: |duel, by| [by.user, by.user.other()].into_iter().all(|side| can_bring_back(duel, side)),
            target: Targets::Ask(both_pick),
            run: |duel, by| {
                duel.all_at_once();
                for (side, card) in picked_by_both(duel, by) {
                    if duel.is_in_graveyard(card) {
                        duel.special_summon(side, card, Position::Set);
                    }
                }
            },
            ..EFFECT
        }),
    ),
    (
        "Spear Cretin",
        Rules {
            flip: Some(Effect {
                cost: Cost::Other(|duel, by| {
                    if let Some(state) = duel.own_state(by) {
                        state.is_spent = true;
                    }
                }),
                ..EFFECT
            }),
            on: &[(
                On::LeftTable,
                Effect {
                    can_use: |_, by| by.was_spent,
                    target: Targets::Ask(both_pick),
                    run: |duel, by| {
                        let picked = picked_by_both(duel, by);
                        duel.all_at_once();
                        bring_back(duel, by, picked);
                    },
                    ..EFFECT
                },
            )],
            ..NOTHING
        },
    ),
    (
        "Card of Safe Return",
        Rules {
            watches: Some(|duel, own, event| {
                let (Event::Summoned { spot, how: How::Special, .. } | Event::Set { spot, .. }) = event else { return };
                if !duel.monster(spot).is_some_and(|monster| monster.was_revived && monster.card.owner == own.side) {
                    return;
                }
                if duel.is_together > 0 {
                    duel.count(own, own.side);
                } else {
                    draw_one(duel, own);
                }
            }),
            settles: Some(Settling {
                order: 5,
                run: |duel, by| {
                    let has_waited = duel.take_count(by).is_some();
                    if has_waited {
                        by.spot.into_iter().for_each(|own| draw_one(duel, own));
                    }
                    has_waited
                },
            }),
            ..used(EFFECT)
        },
    ),
    (
        "Call Of The Haunted",
        Rules {
            takes_along: Some(|duel, own, other, _| {
                let was_working = duel.state(own).is_some_and(|state| !state.in_use && !state.negated);
                was_working && duel.tied(own) == Some(other)
            }),
            goes_with: &[Leaving::Destroyed, Leaving::DestroyedInBattle],
            ..used(Effect {
                can_use: |duel, by| duel.can_special_summon(by.user),
                target: Targets::InGraveyard(|duel, by, card| card.owner == by.user && duel.is_revivable(by.user, card)),
                run: |duel, by| {
                    let Some(target) = by.targets.first().filter(|target| duel.is_in_graveyard(target.card)) else { return };
                    if duel.is_there(by) && duel.can_special_summon(by.user) {
                        duel.all_at_once();
                        duel.special_summon(by.user, target.card, Position::Attack);
                        if let Some(spot) = duel.where_is(target.card) {
                            duel.tie(by, spot);
                        }
                    }
                },
                ..EFFECT
            })
        },
    ),
    (
        "Time Machine",
        Rules {
            fits: |moment| matches!(moment, Moment::DestroyedInBattle { .. }),
            ..used(Effect {
                can_use: |duel, by| {
                    let lost = duel.moments().iter().filter_map(lost_in_battle).filter(|&(card, ..)| duel.is_in_graveyard(card)).count();
                    let fits = |(card, from, _): (Card, Spot, _)| {
                        duel.is_in_graveyard(card) && duel.is_revivable(by.user, card) && duel.free_zone(from.side).is_some()
                    };
                    lost == 1 && by.moment.as_ref().and_then(lost_in_battle).is_some_and(fits) && duel.allows(Act::SpecialSummon(by.user))
                },
                run: |duel, by| {
                    let Some((card, from, position)) = by.moment.as_ref().and_then(lost_in_battle) else { return };
                    if duel.can_special_summon(by.user) && duel.is_in_graveyard(card) {
                        duel.special_summon(from.side, card, position.face_up());
                    }
                },
                ..EFFECT
            })
        },
    ),
];

const DRAWS_ONE: Effect = Effect {
    can_use: |duel, by| !duel[by.user].deck.is_empty(),
    cost: Cost::Offer(&Cost::Free),
    run: |duel, by| {
        if duel.is_there(by) {
            duel.draw_cards(by.user, 1);
        }
    },
    ..EFFECT
};

fn draw_one(duel: &mut Duel, own: Spot) {
    if let Some(card) = duel.card_at(own) {
        duel.queue(Use { is_power: true, ..Use::new(card, own.side, Some(own), &DRAWS_ONE) });
    }
}

pub fn can_bring_back(duel: &Duel, side: Side) -> bool {
    duel.can_special_summon(side) && !duel.own_revivable(side).is_empty()
}

/// Each player picks a monster of their own graveyard, the one who uses the card first.
fn both_pick(duel: &mut Duel, by: &Use) {
    pick_own(duel, by, by.user, true);
}

fn pick_own(duel: &mut Duel, by: &Use, side: Side, is_first: bool) {
    let mut choices = if duel.can_special_summon(side) { duel.own_revivable(side) } else { Vec::new() };
    choices.retain(|&card| card != by.card);
    let next = move |duel: &mut Duel, by: &Use| {
        if is_first {
            pick_own(duel, by, side.other(), false);
        }
    };
    if choices.is_empty() {
        return next(duel, by);
    }
    duel.ask_card(side, by, choices, move |duel, by, card| {
        duel.target_picked(Choice::Card(card));
        next(duel, by);
    });
}

/// What they picked, as far as they can summon it. The turn player's comes first.
const COME_BACK: Duty = Duty {
    order: 22,
    in_graveyard: true,
    run: |duel, by| {
        if duel.can_special_summon(by.user) && duel.is_in_graveyard(by.card) {
            duel.special_summon(by.user, by.card, Position::Defense);
        }
    },
};

const CALL_BEATEN: Duty =
    Duty { order: 11, in_graveyard: false, run: |duel, by| duel.queue(Use { spot: None, effect: &BRING_BEATEN, ..by.clone() }) };

const BRING_BEATEN: Effect = Effect {
    can_use: |duel, by| beaten_one(duel, by).is_some(),
    cost: Cost::Other(|duel, by| {
        duel.ask_yes_or_no(by.user, by, |duel, _, yes| {
            if !yes {
                duel.not_paid();
            }
        });
    }),
    run: |duel, by| {
        if let Some(card) = beaten_one(duel, by) {
            duel.revive(by, card);
        }
    },
    ..EFFECT
};

fn beaten_one(duel: &Duel, by: &Use) -> Option<Card> {
    let card = by.targets.first()?.card;
    let can_come = duel.can_special_summon(by.user) && duel.is_in_graveyard(card) && duel.is_revivable(by.user, card);
    can_come.then_some(card)
}

fn picked_by_both(duel: &Duel, by: &Use) -> Vec<(Side, Card)> {
    let picked = [duel.active(), duel.active().other()].into_iter().filter(|&side| duel.allows(Act::SpecialSummon(side)));
    picked.filter_map(|side| Some((side, by.targets.iter().map(|target| target.card).find(|card| card.owner == side)?))).collect()
}

/// One after another, those that are only special summoned face up.
fn bring_back(duel: &mut Duel, by: &Use, mut left: Vec<(Side, Card)>) {
    if left.is_empty() {
        return;
    }
    let (side, card) = left.remove(0);
    if duel.free_zone(side).is_none() || !duel.is_in_graveyard(card) {
        return bring_back(duel, by, left);
    }
    let other = if duel.special_only(card).is_some() { Position::Defense } else { Position::Set };
    duel.ask_position(side, by, card, other, move |duel, by, position| {
        duel.special_summon(side, card, position);
        bring_back(duel, by, left.clone());
    });
}

fn lost_in_battle(moment: &Moment) -> Option<(Card, Spot, Position)> {
    match *moment {
        Moment::DestroyedInBattle { card, from, position } => Some((card, from, position)),
        _ => None,
    }
}
