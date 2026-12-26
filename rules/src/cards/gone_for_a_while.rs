use super::destroying::own_monster;
use super::discarding::opponent_has_hand;
use super::Cards;
use crate::card::Card;
use crate::duel::{Duel, Phase, Side};
use crate::effect::{Effect, Target, Targets, Use, EFFECT};
use crate::rules::{used, Duty};

/// Cards that take others out of the duel until a later standby phase.
pub const CARDS: Cards = &[
    (
        "Interdimensional Matter Transporter",
        used(Effect {
            target: Targets::OnTable(own_monster),
            run: |duel, by| {
                let Some(target) = duel.reach_target(by) else { return };
                let turns = match duel.phase() {
                    _ if by.user != duel.active() => 1,
                    Phase::Draw => 0,
                    _ => 2,
                };
                duel.send_away(target);
                come_back_later(duel, by, by.targets[0].card, by.user, turns, &TO_ITS_PLACE);
            },
            ..EFFECT
        }),
    ),
    (
        "Lightforce Sword",
        used(Effect {
            can_use: opponent_has_hand,
            run: |duel, by| {
                let side = by.user.other();
                if let Some(card) = duel.random_in_hand(side).and_then(|hand| duel[side].hand.get(hand).copied()) {
                    duel.remove(card);
                    let turns = if side == duel.active() { 6 } else { 7 };
                    come_back_later(duel, by, card, side, turns, &TO_HAND);
                }
            },
            ..EFFECT
        }),
    ),
];

const TO_ITS_PLACE: Duty = Duty { order: 0, in_graveyard: false, run: |duel, by| gone(by).for_each(|card| duel.come_back(card)) };
const TO_HAND: Duty = Duty {
    order: 1,
    in_graveyard: false,
    run: |duel, by| {
        duel.put_off(by.clone(), false, |duel, by| gone(by).for_each(|card| duel.removed_to_hand(by.user, card)));
    },
};

fn gone(by: &Use) -> impl Iterator<Item = Card> + '_ {
    by.targets.iter().map(|target| target.card)
}

fn come_back_later(duel: &mut Duel, by: &Use, card: Card, side: Side, turns: u8, duty: &'static Duty) {
    let by = Use { user: side, targets: vec![Target::from(card)], ..by.clone() };
    duel.do_later(&by, Phase::Standby, turns, duty);
}
