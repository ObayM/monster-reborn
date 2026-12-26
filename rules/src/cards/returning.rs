use super::Cards;
use crate::duel::Duel;
use crate::effect::{used, Effect, On, Rules, Targets, Use, EFFECT, NOTHING};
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
        "Penguin Soldier",
        Rules {
            on: &[(
                On::Flip,
                Effect {
                    target: Targets::UpTo(2, |duel, _, spot| duel.monster(spot).is_some()),
                    run: |duel, by| duel.return_to_hand(&duel.all_targets(by)),
                    ..EFFECT
                },
            )],
            ..NOTHING
        },
    ),
];

fn other_spells(duel: &Duel, by: &Use) -> Vec<Spot> {
    duel.spells().filter(|&spot| by.spot != Some(spot)).collect()
}
