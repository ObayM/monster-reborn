use super::destroying::opponents_monster;
use super::Cards;
use crate::card::Race;
use crate::duel::Duel;
use crate::effect::{Effect, Moment, Targets, EFFECT};
use crate::leaving::Leaving;
use crate::rules::{used, Act, Rules};
use crate::table::Spot;
use crate::worth::Change;

/// Cards that keep monsters from attacking, or make it harder.
pub const CARDS: Cards = &[
    (
        "Insect Barrier",
        Rules {
            forbids: Some(
                |duel, from, act| matches!(act, Act::DeclareAttack(spot) if spot.side != from.side && duel.race(spot) == Race::Insect),
            ),
            ..used(EFFECT)
        },
    ),
    (
        "Spellbinding Circle",
        Rules {
            forbids: Some(|duel, from, act| matches!(act, Act::ChangePosition(spot) if duel.tied(from) == Some(spot))),
            goes_with: &[Leaving::Destroyed, Leaving::DestroyedInBattle, Leaving::Negated],
            ..used(Effect {
                target: Targets::OnTable(opponents_monster),
                run: |duel, by| duel.target(by).into_iter().for_each(|target| duel.hold_down(by, target)),
                ..EFFECT
            })
        },
    ),
    (
        "Shadow Spell",
        Rules {
            forbids: Some(|duel, from, act| matches!(act, Act::Attack(spot) | Act::ChangePosition(spot) if duel.tied(from) == Some(spot))),
            goes_with: Leaving::ANY,
            change: Some(|duel, from, spot| if duel.tied(from) == Some(spot) { Change::Add(-700, 0) } else { Change::Nothing }),
            fits: |moment| matches!(moment, Moment::Met { .. }),
            ..used(Effect {
                target: Targets::OnTable(|duel, by, spot| opponents_monster(duel, by, spot) && duel.is_face_up(spot)),
                run: |duel, by| duel.target(by).into_iter().for_each(|target| duel.tie(by, target)),
                ..EFFECT
            })
        },
    ),
    ("The Dark Door", Rules { forbids: Some(|_, _, act| act == Act::AttackToo), ..used(EFFECT) }),
    (
        "Gravekeeper's Servant",
        Rules {
            toll: Some(|duel, from, attacker| {
                if attacker.side != from.side && !duel.ignores_spells(attacker) {
                    duel.discard_from_deck(attacker.side, 1);
                }
            }),
            forbids: Some(|duel, from, act| {
                let is_short = |side| duel[side].deck.len() < same_at_work(duel, from);
                matches!(act, Act::DeclareAttack(spot) if spot.side != from.side && is_short(spot.side))
            }),
            ..used(EFFECT)
        },
    ),
];

/// How many of this card work on its player's side.
fn same_at_work(duel: &Duel, from: Spot) -> usize {
    let id = duel.card_at(from).map(|card| card.id);
    duel.working().filter(|&spot| spot.side == from.side && duel.card_at(spot).map(|card| card.id) == id).count()
}
