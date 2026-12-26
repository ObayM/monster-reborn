use super::destroying::{is_face_up, opponents_monster, own_monster};
use super::names::is_named;
use super::Cards;
use crate::card::Race;
use crate::duel::{Duel, Phase};
use crate::effect::{Effect, Targets, Use, EFFECT};
use crate::marks::PlayerMark;
use crate::rules::{used, Act};
use crate::table::Spot;
use crate::worth::Change;

/// Their player can't battle this turn, even if they're negated.
pub const CARDS: Cards = &[
    (
        "Soul Exchange",
        used(Effect {
            can_use: |duel, _| duel.phase() == Phase::Main1,
            target: Targets::OnTable(opponents_monster),
            always_runs: true,
            run: |duel, by| {
                if duel.is_turned_away(by) {
                    return;
                }
                duel.mark_player(by.user, PlayerMark::NoBattle, 0);
                if let Some(target) = duel.target(by).filter(|_| !duel.is_stopped_now()) {
                    duel.mark(by, target, Change::TributeFor(by.user));
                }
            },
            ..EFFECT
        }),
    ),
    (
        "Makiu",
        used(Effect {
            can_use: |duel, by| {
                let is_open = |spot: Spot| opponents_monster(duel, by, spot) && duel.is_face_up(spot);
                duel.phase() == Phase::Main1 && duel.monsters().any(is_open)
            },
            target: Targets::OnTable(conducts),
            always_runs: true,
            run: |duel, by| {
                duel.mark_player(by.user, PlayerMark::NoBattle, 0);
                let fits = |&target: &Spot| conducts(duel, by, target) && duel.allows(Act::Target(target, by.card));
                let Some(target) = duel.target(by).filter(|_| !duel.is_stopped_now()).filter(fits) else { return };
                let attack = duel.stats(target).attack;
                duel.destroy_where(|duel, spot| {
                    opponents_monster(duel, by, spot) && duel.is_face_up(spot) && duel.stats(spot).defense <= attack
                });
            },
            ..EFFECT
        }),
    ),
];

fn conducts(duel: &Duel, by: &Use, spot: Spot) -> bool {
    let is_skull = duel.is_face_up(spot) && is_named(duel, spot, "Summoned Skull");
    own_monster(duel, by, spot) && (is_skull || is_face_up(duel, spot, Race::Thunder))
}
