use super::destroying_spells::other_spell;
use super::Cards;
use crate::duel::Duel;
use crate::effect::{Effect, Targets, Use, EFFECT};
use crate::rules::{on_flip, used, Duty, On, Rules, NOTHING};
use crate::table::Spot;

pub const CARDS: Cards = &[
    (
        "Giant Trunade",
        used(Effect {
            can_use: |duel, by| !other_spells(duel, by).is_empty(),
            run: |duel, by| duel.return_to_hand(&other_spells(duel, by)),
            ..EFFECT
        }),
    ),
    (
        "Spiritualism",
        Rules {
            cannot_be_negated: true,
            ..used(Effect {
                target: Targets::OnTable(|duel, by, spot| spot.side != by.user && duel.spell(spot).is_some()),
                run: |duel, by| {
                    if let Some(target) = duel.target(by) {
                        duel.return_to_hand(&[target]);
                    }
                },
                ..EFFECT
            })
        },
    ),
    (
        "Penguin Soldier",
        on_flip(Effect {
            target: Targets::UpTo(2, |duel, _, spot| duel.monster(spot).is_some()),
            run: |duel, by| duel.return_to_hand(&duel.all_targets(by)),
            ..EFFECT
        }),
    ),
    (
        "Tornado Bird",
        on_flip(Effect {
            target: Targets::Each(&[other_spell, other_spell]),
            run: |duel, by| duel.return_to_hand(&duel.all_targets(by)),
            ..EFFECT
        }),
    ),
    (
        "Susa Soldier",
        Rules {
            end: Some(Duty {
                order: 11,
                in_graveyard: false,
                run: |duel, by| {
                    if let Some(spot) = by.spot.filter(|&spot| by.user == duel.active() && duel.works(spot)) {
                        duel.return_to_hand(&[spot]);
                    }
                },
            }),
            ..NOTHING
        },
    ),
    ("Evilswarm Hraesvelg", on_flip(return_one(|duel, _, spot| duel.monster(spot).is_some()))),
    (
        "Crass Clown",
        Rules { on: &[(On::ToAttack, return_one(|duel, by, spot| spot.side != by.user && duel.monster(spot).is_some()))], ..NOTHING },
    ),
];

const fn return_one(fits: fn(&Duel, &Use, Spot) -> bool) -> Effect {
    Effect { target: Targets::OnTable(fits), run: |duel, by| duel.return_to_hand(&duel.all_targets(by)), ..EFFECT }
}

fn other_spells(duel: &Duel, by: &Use) -> Vec<Spot> {
    duel.spells().filter(|&spot| by.spot != Some(spot)).collect()
}
