//! When a card can be used, and using it.
use crate::card::{Kind, Trap};
use crate::chain::{ChainStep, Link};
use crate::duel::{Duel, Event, Phase, Side, ZONES};
use crate::effect::{Moment, Use};
use crate::rules::Act;
use crate::table::{Spot, Zone};

impl Duel {
    /// The table without the field card, and the hand in the player's own turn.
    pub(crate) fn own_places(&self, side: Side) -> impl Iterator<Item = Spot> {
        let hand = if side == self.active { self[side].hand.len() } else { 0 };
        let table = (0..ZONES).map(Zone::Monster).chain((0..ZONES).map(Zone::Spell));
        table.chain((0..hand).map(Zone::Hand)).map(move |zone| Spot { side, zone })
    }

    pub(crate) fn usable_spots(&self, side: Side) -> Vec<Spot> {
        self.own_places(side).filter(|&spot| self.usable(side, spot).is_some()).collect()
    }

    /// Using the spell or trap that lies here, if that's allowed now.
    pub(crate) fn usable(&self, user: Side, spot: Spot) -> Option<Use> {
        let card = self.card_at(spot)?;
        let kind = self.kind(card);
        let is_out = self.is_face_up(spot);
        let is_monster_in_hand = kind.is_monster() && matches!(spot.zone, Zone::Hand(_));
        let effect = match self.rules_at(spot)? {
            rules if is_out => &rules.power,
            rules if is_monster_in_hand => &rules.from_hand,
            rules => &rules.activate,
        }
        .as_ref()?;
        match spot.zone {
            _ if is_out => self.state(spot).filter(|state| !state.in_use && !(effect.once_a_turn && state.was_used)).map(|_| ())?,
            _ if is_monster_in_hand => (self.moments.is_empty() && self.can_play(user, card)).then_some(())?,
            Zone::Hand(_) => {
                if !matches!(kind, Kind::Spell(_)) || user != self.active || !self.can_play(user, card) || !self.allows(Act::UseAtOnce) {
                    return None;
                }
                self.spell_room(user, card)?;
            }
            _ => self.spell(spot).filter(|spell| spell.ready).map(|_| ())?,
        }
        if kind.is_monster() && self.chain.iter().any(|link| link.by.spot == Some(spot)) {
            return None;
        }
        let mut by = Use::new(card, user, Some(spot), effect);
        by.is_power = is_out;
        by.answers = self.chain.len().checked_sub(1);
        let is_its_phase = match self.phase {
            Phase::Standby => effect.in_standby,
            _ if effect.in_standby => return None,
            phase => user == self.active && matches!(phase, Phase::Main1 | Phase::Main2),
        };
        let nothing_happened = self.moments.is_empty() && !self.put_off.iter().any(|it| it.can_be_answered);
        let enough = match self.chain.last() {
            Some(link) => self.speed(&link.by).max(2),
            None if is_its_phase && (nothing_happened || kind.is_monster()) => 1,
            None => 2,
        };
        if self.speed(&by) < enough {
            return None;
        }
        let can_use = |by: &Use| (!self.is_in_fight() || self.works_in_fight(by)) && self.can_use(by);
        if self.moments.is_empty() {
            by.moment = self.chain.last().and_then(|link| link.by.moment);
            return can_use(&by).then_some(by);
        }
        self.moments.iter().find_map(|&moment| {
            by.moment = Some(moment);
            can_use(&by).then(|| by.clone())
        })
    }

    fn speed(&self, by: &Use) -> u8 {
        self.kind(by.card).speed() + by.effect.is_quick as u8
    }

    fn works_in_fight(&self, by: &Use) -> bool {
        self.kind(by.card) == Kind::Trap(Trap::Counter)
            || by.moment.is_some_and(|moment| moment.is_of_fight() && (self.rules(by.card).fits)(&moment))
    }

    pub(crate) fn can_use(&self, by: &Use) -> bool {
        self.allows(Act::Use(by.card)) && self.can_pay(by, by.effect.cost) && (by.effect.can_use)(self, by) && self.has_targets(by)
    }

    /// Uses the spell or trap that lies face down here on nothing in particular, even if its player doesn't want to.
    /// Whether that's allowed now.
    pub fn use_set_card(&mut self, spot: Spot) -> bool {
        let by = self.set_card_to_use(spot, None);
        by.map(|by| self.turn_up_to_use(by)).is_some()
    }

    /// Using the set card here on this and nothing else, if that's allowed.
    pub(crate) fn set_card_to_use(&self, spot: Spot, moment: Option<Moment>) -> Option<Use> {
        let card = self.spell(spot).filter(|spell| spell.ready && !spell.face_up)?.card;
        let mut by = Use::new(card, spot.side, Some(spot), self.rules(card).activate.as_ref()?);
        by.moment = moment;
        self.can_use(&by).then_some(by)
    }

    pub(crate) fn turn_up_to_use(&mut self, by: Use) {
        if let Some(Some(spell)) = by.spot.and_then(|spot| self.spell_slot(spot)) {
            spell.face_up = true;
        }
        self.start(by);
    }

    /// Turns the card up or lays it on the table, and puts it on the chain.
    pub(crate) fn use_card(&mut self, side: Side, spot: Spot) {
        if let Some(by) = self.usable(side, spot) {
            self.use_at_once(by);
        }
    }

    /// Without looking again whether it's allowed.
    pub(crate) fn use_at_once(&mut self, mut by: Use) {
        let (Some(spot), side) = (by.spot, by.user) else { return };
        if let Zone::Hand(hand) = spot.zone {
            if self.kind(by.card).is_monster() && self.rules(by.card).as_equip.is_none() {
                self.pay_toll(side);
                self.discard_as_cost(side, hand);
                by.spot = None;
            } else {
                by.spot = self.lay_spell(side, hand, true);
            }
        }
        let since = self.next_number();
        if let Some(Some(spell)) = by.spot.and_then(|spot| self.spell_slot(spot)).filter(|slot| slot.is_some_and(|spell| !spell.face_up)) {
            spell.face_up = true;
            spell.state.since = since;
        }
        // the original forgets by now what happened, and a card that needs that is stuck on the table. The next one is
        // used without paying or picking targets for it
        if self.moments.is_empty() && by.moment.take().is_some() && !self.can_use(&by) {
            self.set_in_use(&by, true);
            self.stuck += 1;
            self.chain_step = Some(ChainStep::AskFirst);
            return;
        }
        self.events.push(Event::Used { side, card: by.card });
        if self.chain_step.is_some() {
            self.set_in_use(&by, true);
            self.chain.push(Link::new(by));
            self.chain_step = Some(if self.stuck > 0 { ChainStep::AskFirst } else { ChainStep::Pay(self.chain.len() - 1) });
            self.stuck = self.stuck.saturating_sub(1);
        } else {
            self.set_in_use(&by, true);
            self.waiting.push(by);
        }
    }

    pub(crate) fn set_in_use(&mut self, by: &Use, in_use: bool) {
        if let Some(state) = self.own_state(by).filter(|_| !by.is_power) {
            state.in_use = in_use;
        }
    }

    /// An effect that starts by itself, as soon as nothing else is going on.
    pub(crate) fn queue(&mut self, by: Use) {
        if self.before_leaving.as_deref().unwrap_or(self).can_use(&by) {
            self.start(by);
        }
    }

    pub(crate) fn start(&mut self, by: Use) {
        self.set_in_use(&by, true);
        self.events.push(Event::Used { side: by.user, card: by.card });
        self.waiting.push(by);
    }
}
