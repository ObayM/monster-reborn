//! What cards let happen, and what they do nothing to.
use crate::card::{Card, Frame, Kind};
use crate::duel::{Duel, Side};
use crate::rules::{Act, SpecialOnly};
use crate::table::Spot;

impl Duel {
    /// Whether no card on the table forbids this.
    pub fn allows(&self, act: Act) -> bool {
        let is_beyond = |from| match act {
            Act::Attack(spot) | Act::DeclareAttack(spot) => self.card_at(from).is_some_and(|card| self.ignores(spot, card)),
            _ => false,
        };
        let forbids = |from| self.rules_at(from).and_then(|rules| rules.forbids).is_some_and(|forbids| forbids(self, from, act));
        let is_no_target = matches!(act, Act::Target(spot, card) if !self.can_try(spot, card));
        !is_no_target && !self.marks_forbid(act) && !self.working().any(|from| forbids(from) && !is_beyond(from))
    }

    /// Whether spells do nothing to the monster here.
    pub fn ignores_spells(&self, spot: Spot) -> bool {
        let ignores = self.rules_at(spot).and_then(|rules| rules.ignores_spells);
        ignores.is_some_and(|ignores| self.is_face_up(spot) && self.state(spot).is_some_and(|state| !state.negated) && ignores(self, spot))
    }

    /// Whether this card does nothing to the monster here.
    pub(crate) fn ignores(&self, spot: Spot, card: Card) -> bool {
        matches!(self.kind(card), Kind::Spell(_)) && self.ignores_spells(spot)
    }

    /// Whether this card can go at the monster here, even if it does nothing to it.
    pub(crate) fn can_try(&self, spot: Spot, card: Card) -> bool {
        let rules = self.rules(card);
        rules.tries_all || rules.equip.is_some() || !self.ignores(spot, card)
    }

    /// Whether what happens now is done by a card that does nothing to the monster here.
    pub(crate) fn is_out_of_reach(&self, spot: Spot) -> bool {
        self.duty_of.is_none() && self.working_link().is_some_and(|link| self.ignores(spot, link.by.card))
    }

    /// Fusion and ritual monsters are all like that.
    pub fn special_only(&self, card: Card) -> Option<SpecialOnly> {
        let is_made = matches!(self.printed(card).frame, Frame::Fusion | Frame::Ritual);
        self.rules(card).special_only.or(is_made.then_some(SpecialOnly::ByItself))
    }

    /// Whether a card of this player can summon a monster from the hand or deck, as far as the monster itself goes.
    pub fn is_summonable(&self, side: Side, card: Card) -> bool {
        self.kind(card).is_monster()
            && match self.special_only(card) {
                None => true,
                Some(SpecialOnly::ByItself) => false,
                Some(SpecialOnly::With(is_fine)) => is_fine(self, side),
            }
    }

    /// Whether a card of this player can bring a monster back from the graveyard.
    pub fn is_revivable(&self, side: Side, card: Card) -> bool {
        self.kind(card).is_monster()
            && match self.special_only(card) {
                None => true,
                Some(SpecialOnly::ByItself) => self.revivable.contains(&card),
                Some(SpecialOnly::With(is_fine)) => self.revivable.contains(&card) && is_fine(self, side),
            }
    }
}
