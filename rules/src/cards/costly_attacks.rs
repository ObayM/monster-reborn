use super::fighters::fights;
use super::Cards;
use crate::duel::Duel;
use crate::effect::Cost;
use crate::fighting::{Fighting, PLAIN};
use crate::rules::{Act, Rules, NOTHING};
use crate::table::Spot;

/// Life points for attacking.
pub const CARDS: Cards = &[
    ("Dark Elf", fights(Fighting { cost: Cost::Life(1000), ..PLAIN })),
    (
        "Archfiend Interceptor",
        Rules {
            // the original lets monsters that ignore spells off as well
            toll: Some(|duel, _, attacker| {
                if !duel.ignores_spells(attacker) {
                    duel.lose_life(attacker.side, 500);
                }
            }),
            forbids: Some(|duel, own, act| {
                let is_dear = |spot: Spot| duel[spot.side].life <= own_price(duel, spot) + 500 * same_at_work(duel, own);
                matches!(act, Act::DeclareAttack(spot) if is_dear(spot) && !duel.ignores_spells(spot))
            }),
            ..NOTHING
        },
    ),
];

/// What a monster's own effect costs when it attacks.
fn own_price(duel: &Duel, spot: Spot) -> u16 {
    match duel.rules_at(spot).map(|rules| rules.fighting.cost) {
        Some(Cost::Life(amount)) => amount,
        _ => 0,
    }
}

/// How many copies of this card work, for either player.
fn same_at_work(duel: &Duel, own: Spot) -> u16 {
    let id = duel.card_at(own).map(|card| card.id);
    duel.working().filter(|&spot| duel.card_at(spot).map(|card| card.id) == id).count() as u16
}
