use super::equips::{anyone, equip, PUT_ON};
use super::Cards;
use crate::card::Card;
use crate::duel::{Duel, Position};
use crate::effect::{used, Act, Cost, Effect, Rules, Settling, Targets, Use, EFFECT};
use crate::table::{Leaving, Spot};
use crate::worth::Change;

pub const CARDS: Cards = &[
    (
        "Call of the Dark",
        Rules {
            forbids: Some(|duel, _, act| matches!(act, Act::Use(card) if duel.name(card) == "Monster Reborn")),
            settles: Some(Settling { order: 6, run: |duel, _| bury_revived(duel) }),
            ..used(EFFECT)
        },
    ),
    (
        "Monster Reborn",
        used(Effect {
            can_use: |duel, by| duel[by.user].free_zone().is_some(),
            target: Targets::InGraveyard(|duel, by, card| duel.is_revivable(by.user, card)),
            run: |duel, by| {
                if let Some(target) = by.targets.first() {
                    revive_with_mark(duel, by, target.card);
                }
            },
            ..EFFECT
        }),
    ),
    (
        "Premature Burial",
        Rules {
            activate: Some(Effect {
                can_use: |duel, by| duel[by.user].free_zone().is_some() && duel.allows(Act::SpecialSummon(by.user)),
                cost: Cost::Life(800),
                target: Targets::InGraveyard(|duel, by, card| card.owner == by.user && duel.is_revivable(by.user, card)),
                run: |duel, by| {
                    if let Some(own) = by.spot.filter(|_| duel.is_there(by)) {
                        bring_back_with(duel, by, own);
                    }
                },
                ..PUT_ON
            }),
            takes_along: Some(takes_its_monster),
            ..equip(anyone, |_, _, _| Change::Nothing)
        },
    ),
];

/// The monster comes back in attack position with this card on it. If it can't the card is used up.
fn bring_back_with(duel: &mut Duel, by: &Use, own: Spot) {
    let is_stopped = duel.chain().last().is_some_and(|link| duel.is_stopped(link));
    let can_come = !is_stopped && duel[by.user].free_zone().is_some() && duel.allows(Act::SpecialSummon(by.user));
    let card = by.targets.first().map(|target| target.card).filter(|card| can_come && duel[by.user].graveyard.contains(card));
    let Some(card) = card else { return duel.use_up() };
    duel.together(|duel| {
        duel.special_summon(by.user, card, Position::Attack);
        let monster = duel.monsters().find(|&spot| duel.card_at(spot) == Some(card));
        if let Some(monster) = monster {
            duel.attach(own, monster);
        }
    });
}

fn takes_its_monster(duel: &Duel, own: Spot, other: Spot, why: Leaving) -> bool {
    let was_working = duel.is_face_up(own) && duel.state(own).is_some_and(|state| !state.in_use && !state.negated);
    let is_destroyed = matches!(why, Leaving::Destroyed | Leaving::Negated);
    is_destroyed && was_working && duel.equipped(own) == Some(other) && duel.is_face_up(other)
}

/// The mark is for Call of the Dark.
fn revive_with_mark(duel: &mut Duel, by: &Use, card: Card) {
    if duel[by.user].free_zone().is_none() || !duel[card.owner].graveyard.contains(&card) {
        return;
    }
    duel.ask_position(by.user, by, card, Position::Defense, move |duel, by, position| {
        duel.special_summon(by.user, card, position);
        let revived = duel.monsters().find(|&spot| duel.card_at(spot) == Some(card));
        if let Some(spot) = revived {
            duel.mark_for_good(by, spot, Change::Nothing);
        }
    });
}

fn bury_revived(duel: &mut Duel) -> bool {
    let revived: Vec<Spot> = duel.monsters().filter(|&spot| duel.is_marked_by(spot, "Monster Reborn")).collect();
    duel.send_to_graveyard(&revived);
    !revived.is_empty()
}
