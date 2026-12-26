use super::destroying::destroy_all;
use super::names::same_name;
use super::{cannot_attack_now, Cards};
use crate::card::Card;
use crate::duel::{Duel, Event};
use crate::effect::{used, Act, Cost, Duty, Effect, How, Moment, Rules, Target, Targets, Use, EFFECT, NOTHING};
use crate::table::Spot;

pub const CARDS: Cards = &[
    (
        "Vanity's Fiend",
        Rules {
            forbids: Some(|_, _, act| matches!(act, Act::SpecialSummon(_) | Act::SummonToken(_))),
            power: Some(Effect {
                can_use: |duel, by| {
                    let goes_nowhere = duel.working().any(|spot| duel.rules_at(spot).is_some_and(|rules| rules.empties_graveyards));
                    !duel[by.user].hand.is_empty() && !goes_nowhere
                },
                cost: Cost::Other(|duel, by| duel.discard_at_random(by.user)),
                ..destroy_all(|duel, _, spot| duel.monster(spot).is_some_and(|monster| monster.was_special_summoned))
            }),
            ..NOTHING
        },
    ),
    ("Trap Hole", trap_hole(|duel, by| newcomer(duel, by).is_some_and(|spot| duel.stats(spot).attack >= 1000))),
    ("Eatgaboon", trap_hole(|duel, by| newcomer(duel, by).is_some_and(|spot| duel.stats(spot).attack <= 500))),
    ("House of Adhesive Tape", trap_hole(|duel, by| newcomer(duel, by).is_some_and(|spot| duel.stats(spot).defense <= 500))),
    (
        "Torrential Tribute",
        Rules {
            fits: |moment| matches!(moment, Moment::Summoned { .. }),
            ..used(Effect {
                can_use: |_, by| matches!(by.moment, Some(Moment::Summoned { .. })),
                ..destroy_all(|duel, _, spot| duel.monster(spot).is_some())
            })
        },
    ),
    (
        "Chain Destruction",
        Rules {
            fits: |moment| matches!(moment, Moment::Summoned { .. }),
            ..used(Effect {
                can_use: |duel, by| !weak_newcomers(duel, by).is_empty(),
                target: Targets::Ask(|duel, by| duel.target_one_of(by, weak_newcomers(duel, by))),
                run: |duel, by| {
                    let Some(Target { card, spot: Some(spot) }) = by.targets.first() else { return };
                    let player = &duel[spot.side];
                    let hand = player.hand.iter().rev();
                    let piles = player.deck.iter().rev().chain(player.fusions.iter().rev());
                    let same: Vec<Card> = hand.chain(piles).copied().filter(|&other| same_name(duel, other, *card)).collect();
                    same.into_iter().for_each(|card| duel.throw_away(card));
                    duel.shuffle_deck(spot.side);
                },
                ..EFFECT
            })
        },
    ),
    (
        "Vengeful Bog Spirit",
        Rules {
            watches: Some(|duel, _, event| match event {
                Event::Summoned { spot, .. } if !duel.ignores_spells(spot) => cannot_attack_now(duel, spot),
                _ => {}
            }),
            ..used(EFFECT)
        },
    ),
    (
        "Infinite Dismissal",
        Rules {
            end: Some(Duty {
                order: 15,
                in_graveyard: false,
                run: |duel, _| {
                    duel.destroy_where(|duel, spot| {
                        let is_new = duel.monster(spot).is_some_and(|monster| monster.was_summoned_now && monster.position.is_face_up());
                        is_new && duel.stats(spot).level <= 3
                    });
                },
            }),
            ..used(EFFECT)
        },
    ),
];

/// Destroys the monster the other player just summoned, if it's still one it can be used on.
const fn trap_hole(can_use: fn(&Duel, &Use) -> bool) -> Rules {
    let effect = Effect {
        can_use,
        run: |duel, by| {
            if let Some(spot) = newcomer(duel, by).filter(|_| (by.effect.can_use)(duel, by)) {
                duel.destroy(&[spot]);
            }
        },
        ..EFFECT
    };
    Rules { fits: |moment| matches!(moment, Moment::Summoned { how: How::Normal | How::Flip, .. }), ..used(effect) }
}

/// Where the monster lies that the other player just summoned the normal way.
fn newcomer(duel: &Duel, by: &Use) -> Option<Spot> {
    match by.moment {
        Some(Moment::Summoned { spot, card, how: How::Normal | How::Flip }) => {
            let still_there = duel.card_at(spot) == Some(card) && duel.is_face_up(spot);
            (still_there && spot.side != by.user && duel.allows(Act::Target(spot, by.card))).then_some(spot)
        }
        _ => None,
    }
}

/// The monsters Chain Destruction can be used on.
fn weak_newcomers(duel: &Duel, by: &Use) -> Vec<Spot> {
    let summoned = duel.moments().iter().filter_map(|moment| if let Moment::Summoned { spot, .. } = moment { Some(*spot) } else { None });
    let fits = |&spot: &Spot| duel.is_face_up(spot) && duel.stats(spot).attack <= 2000 && duel.allows(Act::Target(spot, by.card));
    summoned.filter(fits).collect()
}
