//! Summoning a monster that can still be stopped before it counts as summoned.
use crate::duel::{Duel, Event, ZONES};
use crate::effect::{How, Moment, Use};
use crate::rules::On;
use crate::table::{Spot, Zone};
use std::cmp::Reverse;

#[derive(Clone, Copy)]
pub(crate) struct Arrival {
    pub spot: Spot,
    pub how: How,
    pub was_in_defense: bool,
}

impl Duel {
    /// A monster lies face up now, however it was summoned.
    pub(crate) fn arrive(&mut self, arrival: Arrival) {
        if arrival.how == How::Special || self.chain.len() > 1 {
            return self.has_arrived(arrival);
        }
        self.moments.clear();
        self.window = None;
        self.set_arriving(arrival.spot, true);
        self.offer_to_stop(arrival, 0);
    }

    /// What it does while it lies there doesn't count yet.
    fn set_arriving(&mut self, spot: Spot, is_arriving: bool) {
        if let Some(state) = self.state_mut(spot) {
            state.in_use = is_arriving;
        }
    }

    /// Asks about one card after the other.
    fn offer_to_stop(&mut self, arrival: Arrival, refused: usize) {
        let Some(by) = self.can_stop(arrival.spot).into_iter().nth(refused) else { return self.has_arrived(arrival) };
        let answered = move |duel: &mut Duel, by: &Use, yes| {
            if yes {
                duel.arriving = Some(arrival);
                duel.turn_up_to_use(by.clone());
            } else {
                duel.offer_to_stop(arrival, refused + 1);
            }
        };
        self.ask_yes_or_no(by.user, &by, answered);
    }

    /// The set cards that can be used on this, one of each kind. The turn player comes first.
    fn can_stop(&self, spot: Spot) -> Vec<Use> {
        let mut found = Vec::new();
        for side in [self.active, self.active.other()] {
            let places = (0..ZONES).map(|zone| Spot { side, zone: Zone::Spell(zone) });
            let mut own: Vec<Use> = places.filter_map(|place| self.set_card_to_use(place, Some(Moment::Summoning(spot)))).collect();
            own.retain(|by| self.rules(by.card).stops_summons);
            // the order the original asks in
            own.sort_by_key(|by| Reverse(by.card.id));
            own.dedup_by_key(|by| by.card.id);
            found.extend(own);
        }
        found
    }

    pub(crate) fn has_arrived(&mut self, arrival: Arrival) {
        let Arrival { spot, how, was_in_defense } = arrival;
        let Some(card) = self.card_at(spot) else { return };
        self.set_arriving(spot, false);
        if let Some(monster) = self.monster_mut(spot).filter(|_| how == How::Flip) {
            monster.position_locked = true;
            monster.was_summoned_now = true;
        }
        self[spot.side].got_monster = true;
        self.note(Event::Summoned { spot, card, how });
        if self.card_at(spot) == Some(card) {
            self.happened(Moment::Summoned { spot, card, how });
            if matches!(how, How::Normal | How::Flip) {
                self.trigger(On::NormalSummoned, card, spot.side, Some(spot));
            }
            self.trigger(On::Summoned, card, spot.side, Some(spot));
        }
        if how == How::Flip {
            if was_in_defense {
                self.trigger(On::ToAttack, card, spot.side, Some(spot));
            }
            self.start_flip_effect(card, spot);
        }
    }
}
