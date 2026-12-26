use super::boosting::face_up_monster;
use super::Cards;
use crate::duel::Phase;
use crate::effect::{Effect, Targets, EFFECT};
use crate::rules::used;
use crate::turn::Skip;

/// Cards that make a player go without a phase or a whole turn.
pub const CARDS: Cards = &[
    ("Time Seal", used(Effect { run: |duel, by| duel.skip_next(by.user.other(), Skip::Draw), ..EFFECT })),
    ("Solomon's Lawbook", used(Effect { run: |duel, by| duel.skip_next(by.user, Skip::Standby), ..EFFECT })),
    (
        "Offerings to the Doomed",
        used(Effect {
            target: Targets::OnTable(face_up_monster),
            run: |duel, by| {
                if let Some(target) = duel.target(by).filter(|&target| face_up_monster(duel, by, target)) {
                    duel.destroy(&[target]);
                    duel.skip_next(by.user, Skip::Draw);
                }
            },
            ..EFFECT
        }),
    ),
    (
        "Cold Wave",
        used(Effect {
            can_use: |duel, by| duel.phase() == Phase::Main1 && !duel[by.user].has_acted,
            run: |duel, by| duel.lock_spells(by.user),
            ..EFFECT
        }),
    ),
    (
        "Gamble",
        used(Effect {
            can_use: |duel, by| {
                let own = &duel[by.user];
                duel[by.user.other()].hand.len() >= 6 && own.hand.len() <= 2 && own.hand.len() + own.deck.len() >= 5
            },
            run: |duel, by| {
                duel.toss_coin(by.user, by, |duel, by, is_right| {
                    if is_right {
                        duel.draw_cards(by.user, 5usize.saturating_sub(duel[by.user].hand.len()));
                    } else {
                        duel.skip_next(by.user, Skip::Turn);
                    }
                });
            },
            ..EFFECT
        }),
    ),
];
