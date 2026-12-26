//! What a card costs.
use crate::duel::Duel;
use crate::effect::{Cost, Use};
use crate::question::{Ask, Then};
use crate::rules::Act;
use crate::table::{Spot, Zone};

impl Duel {
    pub(crate) fn can_pay(&self, by: &Use, cost: Cost) -> bool {
        match cost {
            Cost::Free => true,
            Cost::Life(amount) => self[by.user].life > amount.saturating_add(self.toll(by)),
            Cost::Discard(count) => self.fitting_in_hand(by, |duel, card| duel.allows(Act::DiscardAsCost(card))).len() >= count,
            Cost::DiscardOne(fits) => !self.fitting_in_hand(by, fits).is_empty(),
            Cost::Tribute(count, _) => self.tributes(by, cost).len() >= count,
            Cost::Offer(cost) => self.can_pay(by, *cost),
            Cost::PowerNow | Cost::Other(_) => true,
        }
    }

    pub(crate) fn pay(&mut self, by: &Use, cost: Cost) {
        match cost {
            Cost::Free => {}
            Cost::Life(amount) => self.lose_life(by.user, amount),
            Cost::Discard(count) => self.ask(by.user, Ask::Discard, Then::Pay(count - 1)),
            Cost::DiscardOne(fits) => self.ask_spot(by.user, by, self.fitting_in_hand(by, fits), |duel, by, spot| {
                if let Zone::Hand(hand) = spot.zone {
                    duel.discard_as_cost(by.user, hand);
                }
            }),
            Cost::Tribute(count, _) => self.ask(by.user, Ask::Tribute(self.tributes(by, cost)), Then::Pay(count - 1)),
            Cost::Offer(cost) => {
                let is_too_late = by.spot.is_none() && !self.has_just_left(by.card);
                if is_too_late || !self.can_pay(by, *cost) {
                    self.not_paid();
                } else {
                    self.ask(by.user, Ask::YesOrNo(by.card), Then::PayOffer(cost));
                }
            }
            Cost::PowerNow => match &self.rules(by.card).power {
                Some(power) if (power.can_use)(self, by) && self.can_pay(by, power.cost) => {
                    self.ask_yes_or_no(by.user, by, |duel, by, yes| {
                        duel.chain[duel.picking_for].is_idle = !yes;
                        if yes {
                            duel.pay(by, power.cost);
                        }
                    });
                }
                _ => self.chain[self.picking_for].is_idle = true,
            },
            Cost::Other(pay) => pay(self, by),
        }
    }

    /// The effect that's being paid for doesn't happen.
    pub fn not_paid(&mut self) {
        if let Some(link) = self.chain.get_mut(self.picking_for) {
            link.is_dropped = true;
        }
    }

    /// Whether the player pays for the card after all.
    pub(crate) fn answer_offer(&mut self, wanted: bool, cost: Cost) {
        let link = &mut self.chain[self.picking_for];
        link.is_dropped = !wanted;
        if wanted {
            let by = link.by.clone();
            self.pay(&by, cost);
        }
    }

    /// The monsters that can be given up for a card.
    pub(crate) fn tributes(&self, by: &Use, cost: Cost) -> Vec<Spot> {
        match cost {
            Cost::Offer(cost) => self.tributes(by, *cost),
            Cost::Tribute(_, fits) => self.possible_tributes(by.user).into_iter().filter(|&spot| fits(self, by, spot)).collect(),
            _ => Vec::new(),
        }
    }

    pub(crate) fn can_tribute(&self, spot: Spot) -> bool {
        self.monster(spot).is_some() && self.allows(Act::Tribute(spot))
    }

    pub(crate) fn pay_tribute(&mut self, spot: Spot, more: usize) {
        let Some(card) = self.card_at(spot) else { return };
        let stats = self.stats(spot);
        self.tribute(spot);
        let by = &mut self.chain[self.picking_for].by;
        by.tributes.push((card, stats));
        if more > 0 {
            let by = by.clone();
            self.ask(by.user, Ask::Tribute(self.tributes(&by, by.effect.cost)), Then::Pay(more - 1));
        }
    }
}
