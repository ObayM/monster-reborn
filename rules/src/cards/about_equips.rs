use super::Cards;
use crate::duel::Duel;
use crate::effect::{Effect, Moment, Targets, Use, EFFECT};
use crate::rules::{used, Act, Group, Rules, NOTHING};
use crate::table::{Spot, Zone};
use crate::worth::Change;

pub const CARDS: Cards = &[
    ("Maha Vailo", Rules { own_change: Some(|duel, spot| Change::Add(duel.equips(spot).count() as i32 * 500, 0)), ..NOTHING }),
    ("Gearfried the Iron Knight", Rules { forbids: Some(|_, from, act| act == Act::Carry(from)), ..NOTHING }),
    ("The Emperor's Holiday", Rules { negates: Some(|duel, _, card, spot| duel.is_in(Group::Equips, card, spot)), ..used(EFFECT) }),
    (
        "Armored Glass",
        Rules {
            fits: |moment| *moment == Moment::Equipped,
            ..used(Effect {
                can_use: |_, by| by.moment == Some(Moment::Equipped),
                run: |duel, _| duel.negate_today(Group::Equips),
                ..EFFECT
            })
        },
    ),
    (
        "Tailor of the Fickle",
        Rules { tries_all: true, ..used(Effect { target: Targets::Each(&[can_move, can_move_to]), run: move_equip, ..EFFECT }) },
    ),
    (
        "Collected Power",
        used(Effect {
            can_use: |duel, _| duel.table().any(|spot| duel.is_equip(spot)),
            target: Targets::OnTable(|duel, _, spot| duel.monster(spot).is_some() && duel.is_face_up(spot)),
            run: collect_equips,
            ..EFFECT
        }),
    ),
];

/// It's still on the chain, so it has no monster yet.
fn is_being_used(duel: &Duel, equip: Spot) -> bool {
    duel.state(equip).is_some_and(|state| state.in_use) && duel.equipped(equip).is_none()
}

fn can_move(duel: &Duel, _: &Use, equip: Spot) -> bool {
    let fitting = duel.monsters().filter(|&spot| duel.can_equip(equip, spot) && duel.equipped(equip) != Some(spot)).count();
    duel.is_equip(equip) && fitting > is_being_used(duel, equip) as usize
}

fn can_move_to(duel: &Duel, by: &Use, spot: Spot) -> bool {
    let Some(equip) = by.targets.first().and_then(|target| target.spot) else { return false };
    let now =
        if is_being_used(duel, equip) { duel.answered(by).and_then(|link| link.by.targets.first()?.spot) } else { duel.equipped(equip) };
    duel.can_equip(equip, spot) && now != Some(spot)
}

fn move_equip(duel: &mut Duel, by: &Use) {
    let &[equip, monster] = &duel.all_targets(by)[..] else { return };
    if !can_move(duel, by, equip) || !duel.can_equip(equip, monster) || duel.equipped(equip) == Some(monster) {
        return;
    }
    if !is_being_used(duel, equip) {
        duel.attach(equip, monster);
    } else if duel.answered(by).is_some_and(|link| link.by.spot == Some(equip)) {
        duel.redirect(by, by.targets[1]);
    }
}

fn collect_equips(duel: &mut Duel, by: &Use) {
    let Some(monster) = duel.target(by) else { return };
    let elsewhere = |&spot: &Spot| matches!(spot.zone, Zone::Spell(_)) && duel.is_equip(spot) && duel.equipped(spot) != Some(monster);
    let equips: Vec<Spot> = duel.table().filter(elsewhere).collect();
    let mut wrong = Vec::new();
    for equip in equips {
        if !duel.can_equip(equip, monster) {
            wrong.push(equip);
        } else if !duel.state(equip).is_some_and(|state| state.in_use) {
            duel.attach(equip, monster);
        } else if duel.answered(by).is_some_and(|link| link.by.spot == Some(equip)) {
            duel.redirect(by, by.targets[0]);
        }
    }
    duel.destroy(&wrong);
}
