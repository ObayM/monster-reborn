//! Tokens and the cards that make them.
use super::names::counts_as;
use super::own_strength::with_race;
use super::Cards;
use crate::card::Race;
use crate::duel::{Duel, Position, ZONES};
use crate::effect::{used, Act, Cost, Duty, Effect, Rules, Use, EFFECT, NOTHING};
use crate::fighting::{Fighting, PLAIN};
use crate::ties::PlayerMark;
use crate::worth::Change;

const TOKEN: Rules = Rules { is_token: true, ..NOTHING };

const NO_TRIBUTE: Rules = Rules { forbids: Some(|_, own, act| act == Act::TributeForSummon(own)), ..TOKEN };

pub const CARDS: Cards = &[
    ("Insect Monster Token", TOKEN),
    ("Kuriboh Token", NO_TRIBUTE),
    ("Sheep Token", NO_TRIBUTE),
    ("Slime Token", TOKEN),
    (
        "Multiply",
        used(Effect {
            can_use: |duel, by| duel.allows(Act::SpecialSummon(by.user)),
            cost: Cost::Tribute(1, |duel, _, spot| duel.is_face_up(spot) && counts_as(duel, spot, "Kuriboh")),
            run: |duel, by| summon_tokens(duel, by, "Kuriboh Token", ZONES),
            ..EFFECT
        }),
    ),
    (
        "Scapegoat",
        used(Effect {
            can_use: has_room_for_sheep,
            always_runs: true,
            run: |duel, by| {
                if !duel.is_stopped_now() && has_room_for_sheep(duel, by) {
                    summon_tokens(duel, by, "Sheep Token", 4);
                }
                duel.mark_player(by.user, PlayerMark::NoSummons, 0);
            },
            ..EFFECT
        }),
    ),
    (
        "Jam Breeding Machine",
        Rules {
            forbids: Some(|_, own, act| act == Act::NormalSummon(own.side) || act == Act::SpecialSummon(own.side)),
            standby: Some(Duty {
                order: 23,
                in_graveyard: false,
                run: |duel, by| {
                    let works = by.spot.is_some_and(|spot| duel.works(spot));
                    if works && by.user == duel.active() && duel.allows(Act::SummonToken(by.user)) {
                        duel.summon_token(by.user, "Slime Token", Position::Attack);
                    }
                },
            }),
            ..used(EFFECT)
        },
    ),
    (
        "Insect Queen",
        Rules {
            own_change: Some(|duel, _| Change::Add(200 * with_race(duel, Race::Insect), 0)),
            fighting: Fighting {
                cost: Cost::Tribute(1, |_, by, spot| by.spot != Some(spot)),
                at_the_end: |duel, me, other| {
                    if other.is_beaten && duel.is_still_there(me) {
                        duel.remember(me.spot, me.card);
                    }
                },
                ..PLAIN
            },
            end: Some(Duty {
                order: 14,
                in_graveyard: false,
                run: |duel, by| {
                    let Some(spot) = by.spot.filter(|&spot| duel.works(spot) && duel.remembered(spot) == Some(by.card)) else { return };
                    if duel.can_special_summon(by.user) {
                        duel.summon_token(by.user, "Insect Monster Token", Position::Attack);
                        duel.forget(spot, by.card);
                    }
                },
            }),
            ..NOTHING
        },
    ),
];

fn has_room_for_sheep(duel: &Duel, by: &Use) -> bool {
    let free = duel[by.user].monsters.iter().filter(|zone| zone.is_none()).count();
    free >= 4 && duel.allows(Act::SpecialSummon(by.user)) && !duel[by.user].got_monster
}

fn summon_tokens(duel: &mut Duel, by: &Use, name: &str, count: usize) {
    if duel.allows(Act::SpecialSummon(by.user)) {
        duel.all_at_once();
        (0..count).for_each(|_| duel.summon_token(by.user, name, Position::Defense));
    }
}
