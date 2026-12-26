use super::destroying::opponents_monster;
use super::Cards;
use crate::card::Race;
use crate::duel::Duel;
use crate::effect::{used, Act, Duty, Effect, Moment, Rules, Targets, EFFECT};
use crate::table::{Leaving, Spot};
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
            goes_with_monster: &[Leaving::Destroyed, Leaving::DestroyedInBattle, Leaving::Negated],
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
            goes_with_monster: Leaving::ANY,
            change: Some(|duel, from, spot| if duel.tied(from) == Some(spot) { Change::Add(-700, 0) } else { Change::Nothing }),
            fits: |moment| matches!(moment, Moment::Met { .. }),
            ..used(Effect {
                target: Targets::OnTable(|duel, by, spot| opponents_monster(duel, by, spot) && duel.is_face_up(spot)),
                run: |duel, by| duel.target(by).into_iter().for_each(|target| duel.tie(by, target)),
                ..EFFECT
            })
        },
    ),
    (
        "The Dark Door",
        Rules {
            toll: Some(|duel, from, attacker| {
                let card = duel.card_at(attacker);
                if let Some(state) = duel.state_mut(from) {
                    state.noted = card;
                }
            }),
            forbids: Some(|duel, from, act| {
                let first = duel.state(from).and_then(|state| state.noted);
                matches!(act, Act::Attack(spot) if first.is_some() && first != duel.card_at(spot))
            }),
            battle_end: Some(Duty {
                order: 7,
                in_graveyard: false,
                run: |duel, by| {
                    if let Some(state) = duel.own_state(by) {
                        state.noted = None;
                    }
                },
            }),
            ..used(EFFECT)
        },
    ),
    (
        "Gravekeeper's Servant",
        Rules {
            toll: Some(|duel, from, attacker| {
                if attacker.side != from.side {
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
