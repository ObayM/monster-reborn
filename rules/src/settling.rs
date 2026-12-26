//! What follows by itself from how the table looks.
use crate::card::{Card, Kind, Spell, Trap};
use crate::duel::{Duel, Side};
use crate::effect::{Use, EFFECT};
use crate::rules::Group;
use crate::table::Spot;

impl Duel {
    /// What follows by itself from how the table looks: cards that stop working, equips that don't fit any more,
    /// monsters that change sides. Hands with a card everybody saw are shuffled.
    pub(crate) fn settle(&mut self) {
        while self.settle_once() {}
    }

    fn settle_once(&mut self) -> bool {
        if self.settle_negation() || self.settle_cards() {
            return true;
        }
        for side in [self.active, self.active.other()] {
            let is_shown = self.is_hand_shown(side);
            if is_shown == self[side].shuffle_hand {
                continue;
            }
            let player = &mut self.players[side];
            player.shuffle_hand = is_shown;
            if !is_shown {
                self.random.shuffle_cards(&mut player.hand);
            }
        }
        let monsters: Vec<Spot> = self.monsters().collect();
        monsters.into_iter().any(|spot| self.settle_monster(spot))
    }

    fn is_hand_shown(&self, side: Side) -> bool {
        self.working_with(|rules| rules.shows_hand).any(|(spot, shows)| shows(self, spot, side))
    }

    fn settle_cards(&mut self) -> bool {
        let face_up = self.having(|rules| rules.settles).filter(|&(spot, _)| self.is_face_up(spot));
        let mut settling: Vec<_> =
            face_up.filter_map(|(spot, it)| Some((it, Use::new(self.card_at(spot)?, spot.side, Some(spot), &EFFECT)))).collect();
        settling.sort_by_key(|(it, _)| it.order);
        settling.into_iter().any(|(it, by)| (it.run)(self, &by))
    }

    /// Whether some card started or stopped working because of another one.
    pub(crate) fn settle_negation(&mut self) -> bool {
        let face_up = self.table().filter(|&spot| self.is_face_up(spot));
        let now = face_up.map(|spot| (spot, self.is_negated(spot)));
        let changed: Vec<(Spot, bool)> =
            now.filter(|&(spot, negated)| self.state(spot).is_some_and(|state| state.negated != negated)).collect();
        for &(spot, negated) in &changed {
            if let Some(state) = self.state_mut(spot) {
                state.negated = negated;
            }
            if let Some(works_again) = self.rules_at(spot).and_then(|rules| rules.works_again).filter(|_| !negated) {
                works_again(self, spot);
            }
        }
        !changed.is_empty()
    }

    /// Whether one of the cards on the table keeps this one from working.
    pub(crate) fn is_negated(&self, spot: Spot) -> bool {
        self.card_at(spot).is_some_and(|card| self.is_card_negated(card, spot))
    }

    /// The same for a card that was used here and may be gone.
    pub(crate) fn is_card_negated(&self, card: Card, spot: Spot) -> bool {
        !self.rules(card).cannot_be_negated
            && (self.negated_today.iter().any(|&group| self.is_in(group, card, spot))
                || self.having(|rules| rules.negates).any(|(from, negates)| {
                    self.is_face_up(from)
                        && self.state(from).is_some_and(|state| (!state.in_use || from.monster_zone().is_some()) && !state.leaving)
                        && negates(self, from, card, spot)
                        && !self.is_negated(from)
                }))
    }

    /// Whether a card is one of these while it lies there.
    pub fn is_in(&self, group: Group, card: Card, spot: Spot) -> bool {
        let kind = self.kind(card);
        match group {
            Group::Equips => kind == Kind::Spell(Spell::Equip) || self.is_equip(spot),
            Group::FieldSpells => kind == Kind::Spell(Spell::Field),
            Group::LastingSpells => kind == Kind::Spell(Spell::Lasting),
            Group::LastingTraps => kind == Kind::Trap(Trap::Lasting),
        }
    }

    /// Until the turn ends these cards don't work.
    pub fn negate_today(&mut self, group: Group) {
        self.negated_today.push(group);
    }

    pub fn is_negated_today(&self, group: Group) -> bool {
        self.negated_today.contains(&group)
    }
}
