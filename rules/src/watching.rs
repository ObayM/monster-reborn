//! What cards do by themselves when something happens.
use crate::card::Card;
use crate::duel::{Duel, Event, Side};
use crate::effect::{Moment, Use};
use crate::rules::On;
use crate::table::Spot;

impl Duel {
    /// Starts what the card does when this happens to it.
    pub(crate) fn trigger(&mut self, on: On, card: Card, user: Side, spot: Option<Spot>) {
        self.trigger_by(on, card, user, spot, None);
    }

    /// Starts what the cards of this player on the table do when this happens.
    pub(crate) fn trigger_all(&mut self, on: On, side: Side, moment: Option<Moment>) {
        for spot in self.working().filter(|spot| spot.side == side).collect::<Vec<_>>() {
            if let Some(card) = self.card_at(spot) {
                self.trigger_by(on, card, side, Some(spot), moment);
            }
        }
    }

    fn trigger_by(&mut self, on: On, card: Card, user: Side, spot: Option<Spot>, moment: Option<Moment>) {
        let is_power = spot.is_some_and(|spot| self.spell(spot).is_some());
        for (_, effect) in self.rules(card).on.iter().filter(|(when, _)| *when == on) {
            self.queue(Use { is_power, moment, ..Use::new(card, user, spot, effect) });
        }
    }

    /// Shows what happened, to the cards that wait for it too.
    pub(crate) fn note(&mut self, event: Event) {
        self.events.push(event);
        self.watch(event);
    }

    pub(crate) fn watch(&mut self, event: Event) {
        let watching: Vec<Spot> = self.working().filter(|&spot| self.rules_at(spot).is_some_and(|rules| rules.watches.is_some())).collect();
        for spot in watching {
            if let Some(watches) = self.rules_at(spot).and_then(|rules| rules.watches) {
                watches(self, spot, event);
            }
        }
    }

    /// Counts one more for this card.
    pub fn count(&mut self, spot: Spot, side: Side) {
        if let Some(state) = self.state_mut(spot) {
            let counted = &mut state.counted[side as usize];
            *counted = counted.saturating_add(1);
        }
    }

    /// Begins to count anew. Nothing if there wasn't anything or the card doesn't work.
    pub fn take_count(&mut self, by: &Use) -> Option<[u8; 2]> {
        let spot = by.spot?;
        let counted = std::mem::take(&mut self.state_mut(spot)?.counted);
        (counted != [0, 0] && self.works(spot)).then_some(counted)
    }
}
