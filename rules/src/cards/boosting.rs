use super::Cards;
use crate::card::Race;
use crate::duel::Duel;
use crate::effect::{used, Effect, Moment, Rules, Targets, Use, EFFECT, NOTHING};
use crate::table::Spot;
use crate::worth::Change;

pub const CARDS: Cards = &[
    ("Rush Recklessly", boost(Effect { run: |duel, by| mark_target(duel, by, Change::Add(700, 0)), ..FACE_UP_MONSTER })),
    ("Reinforcements", boost(Effect { run: |duel, by| mark_target(duel, by, Change::Add(500, 0)), ..FACE_UP_MONSTER })),
    (
        "Graceful Dice",
        boost(Effect {
            can_use: |duel, by| duel.monsters().any(|spot| spot.side == by.user && duel.is_face_up(spot)),
            run: |duel, by| {
                let more = (duel.roll(6) as i32 + 1) * 100;
                let own: Vec<Spot> = duel.monsters().filter(|&spot| spot.side == by.user && duel.is_face_up(spot)).collect();
                own.into_iter().for_each(|spot| duel.mark(by, spot, Change::Add(more, more)));
            },
            ..EFFECT
        }),
    ),
    (
        "Machine King",
        Rules {
            change: Some(|duel, from, spot| {
                if from != spot {
                    return Change::Nothing;
                }
                let machines = duel.monsters().filter(|&spot| duel.is_face_up(spot) && duel.race(spot) == Race::Machine);
                Change::Add(machines.count() as i32 * 100, 0)
            }),
            ..NOTHING
        },
    ),
];

/// These also work in the middle of a fight.
const fn boost(effect: Effect) -> Rules {
    Rules { fits: |moment| matches!(moment, Moment::Met { .. }), ..used(effect) }
}

const FACE_UP_MONSTER: Effect =
    Effect { target: Targets::OnTable(|duel, _, spot| duel.monster(spot).is_some() && duel.is_face_up(spot)), ..EFFECT };

fn mark_target(duel: &mut Duel, by: &Use, change: Change) {
    if let Some(target) = duel.target(by).filter(|&target| duel.is_face_up(target)) {
        duel.mark(by, target, change);
    }
}
