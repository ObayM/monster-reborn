use super::destroying::{is_face_up, opponents_monster};
use super::names::is_toon;
use super::{duty, tribute_or_lose, upkeep, Cards};
use crate::card::Race;
use crate::duel::{Duel, Phase};
use crate::duties::UPKEEP;
use crate::effect::{Cost, Effect, Moment, Targets, Use, EFFECT};
use crate::leaving::Leaving;
use crate::marks::PlayerMark;
use crate::rules::{on_flip, used, Act, Duty, On, Rules, NOTHING};
use crate::table::Spot;

pub const CARDS: Cards = &[
    (
        "Gravity Bind",
        Rules { forbids: Some(|duel, _, act| matches!(act, Act::Attack(spot) if duel.stats(spot).level >= 4)), ..used(EFFECT) },
    ),
    (
        "Messenger of Peace",
        Rules {
            forbids: Some(|duel, _, act| matches!(act, Act::DeclareAttack(spot) if duel.stats(spot).attack >= 1500)),
            standby: upkeep::<100>(),
            ..used(EFFECT)
        },
    ),
    ("Majestic Mech - Ohka", Rules { standby: duty(UPKEEP, tribute_or_lose), ..NOTHING }),
    (
        "Swords of Revealing Light",
        Rules {
            stays: true,
            forbids: Some(|duel, from, act| {
                let counts = duel.state(from).is_some_and(|state| state.turns < 3);
                counts && matches!(act, Act::DeclareAttack(spot) if spot.side != from.side)
            }),
            end: goes_after::<3>(),
            ..used(Effect {
                run: |duel, by| {
                    let monsters: Vec<_> = duel.monsters().filter(|spot| spot.side != by.user).collect();
                    duel.flip_up(&monsters);
                },
                ..EFFECT
            })
        },
    ),
    (
        "Toon World",
        Rules {
            takes_along: Some(|duel, _, other, why| {
                why != Leaving::ToHand && is_toon(duel, other) && duel.state(other).is_some_and(|state| !state.negated)
            }),
            ..used(Effect { cost: Cost::Life(1000), ..EFFECT })
        },
    ),
    (
        "Nightmare's Steelcage",
        Rules {
            stays: true,
            forbids: Some(|duel, from, act| matches!(act, Act::Attack(_)) && duel.state(from).is_some_and(|state| state.turns < 2)),
            end: goes_after::<2>(),
            ..used(EFFECT)
        },
    ),
    ("Mask of Restrict", Rules { forbids: Some(|_, _, act| matches!(act, Act::Tribute(_))), ..used(EFFECT) }),
    ("Light of Intervention", Rules { forbids: Some(|_, _, act| act == Act::FaceDown), ..used(EFFECT) }),
    (
        "Goblin Fan",
        Rules { forbids: Some(|duel, _, act| matches!(act, Act::FlipSummon(spot) if duel.stats(spot).level <= 2)), ..used(EFFECT) },
    ),
    (
        "Lord of D.",
        Rules { forbids: Some(|duel, _, act| matches!(act, Act::Target(spot, _) if is_face_up(duel, spot, Race::Dragon))), ..NOTHING },
    ),
    ("Dark-Eyes Illusionist", on_flip(HOLDS_ONE)),
    (
        "Mesmeric Control",
        used(Effect {
            target: Targets::Opponent,
            run: |duel, by| {
                let turns = (by.player != duel.active()) as u8;
                duel.mark_player(by.player, PlayerMark::NoTurning, turns);
            },
            ..EFFECT
        }),
    ),
    (
        "Appropriate",
        Rules {
            fits: |moment| matches!(moment, Moment::Drew(_)),
            on: &[(
                On::OpponentDrew,
                Effect {
                    can_use: drew_more,
                    run: |duel, by| {
                        if duel.is_there(by) {
                            duel.draw_cards(by.user, 2);
                        }
                    },
                    ..EFFECT
                },
            )],
            ..used(Effect { can_use: drew_more, ..EFFECT })
        },
    ),
    ("DNA Surgery", Rules { makes: Some(|duel, from, _| duel.state(from)?.race), ..used(PICKS_RACE) }),
    (
        "The Regulation of Tribe",
        Rules {
            forbids: Some(
                |duel, from, act| matches!(act, Act::DeclareAttack(spot) if duel.state(from).and_then(|state| state.race) == Some(duel.race(spot))),
            ),
            standby: duty(UPKEEP, tribute_or_lose),
            ..used(PICKS_RACE)
        },
    ),
];

/// The other player drew a card, but not as they do every turn.
fn drew_more(duel: &Duel, by: &Use) -> bool {
    duel.phase() != Phase::Draw && matches!(by.moment, Some(Moment::Drew(side)) if side != by.user)
}

const PICKS_RACE: Effect = Effect {
    target: Targets::Ask(|duel, by| {
        duel.ask_race(by.user, by, |duel, by, race| {
            if let Some(state) = duel.own_state(by) {
                state.race = Some(race);
            }
        });
    }),
    ..EFFECT
};

/// The monster picked for it can't attack while this one is out.
pub const HOLDS_ONE: Effect = Effect {
    can_use: |duel, by| !holdable(duel, by).is_empty(),
    // nothing is picked when it was beaten before
    target: Targets::Ask(|duel, by| {
        if duel.is_there(by) {
            duel.ask_target_of(by, holdable(duel, by));
        }
    }),
    run: |duel, by| {
        if let Some(target) = duel.target(by) {
            duel.hold_down(by, target);
        }
    },
    ..EFFECT
};

fn holdable(duel: &Duel, by: &Use) -> Vec<Spot> {
    duel.monsters().filter(|&spot| opponents_monster(duel, by, spot) && duel.allows(Act::Target(spot, by.card))).collect()
}

/// A card that counts the other player's turns and goes when there were so many.
const fn goes_after<const TURNS: u8>() -> Option<Duty> {
    duty(4, count_turn::<TURNS>)
}

fn count_turn<const TURNS: u8>(duel: &mut Duel, by: &Use) {
    let (Some(spot), true) = (by.spot, by.user != duel.active()) else { return };
    let Some(state) = duel.state_mut(spot) else { return };
    state.turns += 1;
    if state.turns == TURNS && !duel.is_turn_skipped() {
        duel.destroy(&[spot]);
    }
}
