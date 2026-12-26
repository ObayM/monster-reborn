//! Fusion and ritual monsters with an effect of their own.
use super::Cards;
use crate::card::Card;
use crate::duel::Duel;
use crate::effect::{Cost, Effect, Targets, EFFECT};
use crate::fighting::{Fighter, Fighting, PLAIN};
use crate::rules::{Act, Equip, On, Rules, NOTHING};
use crate::table::Spot;
use crate::worth::Change;

const ABSORBING: Rules = Rules {
    power: Some(Effect {
        can_use: |duel, by| {
            let has_room = duel[by.user].spells.iter().any(Option::is_none);
            has_room && by.spot.is_some_and(|own| duel.absorbed(own).is_none())
        },
        target: Targets::OnTable(|duel, by, spot| spot.side != by.user && duel.monster(spot).is_some()),
        once_a_turn: true,
        run: |duel, by| {
            let Some(target) = duel.target(by) else { return };
            let has_room = duel[by.user].spells.iter().any(Option::is_none);
            if duel.is_there(by) && by.spot.is_some_and(|own| duel.is_face_up(own)) && has_room {
                duel.absorb(by, target);
            } else {
                duel.send_to_graveyard(&[target]);
            }
        },
        ..EFFECT
    }),
    as_equip: Some(&Rules {
        equip: Some(Equip {
            fits: |_, _, _| false,
            sticks: true,
            change: |duel, equip, _| {
                let taken = duel.card_at(equip).map_or_else(Default::default, |card| duel.printed(card));
                Change::Base(taken.attack.into(), taken.defense.into())
            },
        }),
        ..NOTHING
    }),
    fighting: Fighting { result: gives_up_instead, ..PLAIN },
    ..NOTHING
};

/// While it holds a monster, that one is destroyed instead of it.
fn gives_up_instead(duel: &mut Duel, me: &mut Fighter, _: &mut Fighter) {
    if me.is_beaten && duel.allows(Act::Play(me.card)) {
        if let Some(taken) = duel.absorbed(me.spot) {
            me.is_beaten = false;
            me.gives_up = Some(taken);
        }
    }
}

pub const CARDS: Cards = &[
    ("Relinquished", Rules { fighting: Fighting { result: gives_up_instead, shares_damage: true, ..PLAIN }, ..ABSORBING }),
    (
        "Thousand-Eyes Restrict",
        Rules { forbids: Some(|_, own, act| matches!(act, Act::ChangePosition(spot) | Act::Attack(spot) if spot != own)), ..ABSORBING },
    ),
    (
        "The Last Warrior from Another Planet",
        Rules {
            forbids: Some(|_, _, act| matches!(act, Act::NormalSummon(_) | Act::SpecialSummon(_) | Act::SummonToken(_))),
            on: &[(
                On::Summoned,
                Effect {
                    run: |duel, by| {
                        let Some(own) = by.spot else { return };
                        let others: Vec<Spot> = duel.monsters().filter(|&spot| spot.side == own.side && spot != own).collect();
                        duel.destroy(&others);
                    },
                    ..EFFECT
                },
            )],
            ..NOTHING
        },
    ),
    (
        "Chimera the Flying Mythical Beast",
        Rules {
            on: &[(
                On::Left,
                Effect {
                    can_use: |duel, by| duel.can_special_summon(by.user),
                    cost: Cost::Offer(&Cost::Free),
                    target: Targets::InGraveyard(|duel, by, card| card.owner == by.user && is_parent(duel, card)),
                    run: |duel, by| {
                        if let Some(target) = by.targets.first() {
                            duel.revive(by, target.card);
                        }
                    },
                    ..EFFECT
                },
            )],
            ..NOTHING
        },
    ),
];

fn is_parent(duel: &Duel, card: Card) -> bool {
    ["Gazelle the King of Mythical Beasts", "Berfomet"].contains(&duel.name(card)) && duel.is_revivable(card.owner, card)
}
