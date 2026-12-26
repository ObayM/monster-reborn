use crate::card::{Attribute, Card, CardId, Kind, Race, Spell, Trap};
use crate::cards::has_rules;
use crate::duel::{Duel, Monster, Position, Side, SpellCard, ZONES};
use crate::rules::{Act, Rules};

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Zone {
    Monster(usize),
    Spell(usize),
    Field,
    Hand(usize),
}

/// A place of one of the players.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct Spot {
    pub side: Side,
    pub zone: Zone,
}

impl Spot {
    pub fn monster(side: Side, zone: usize) -> Self {
        Spot { side, zone: Zone::Monster(zone) }
    }

    pub fn monster_zone(self) -> Option<usize> {
        if let Zone::Monster(zone) = self.zone {
            Some(zone)
        } else {
            None
        }
    }
}

/// What's remembered about a card while it lies on the table.
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub struct State {
    /// another card keeps it from working
    pub negated: bool,
    /// it's on the chain
    pub in_use: bool,
    /// its effect was already used this turn
    pub was_used: bool,
    /// it attacked this turn and got as far as the fight
    pub has_fought: bool,
    /// it's on its way off the table
    pub leaving: bool,
    /// it did what it only does once while it's out
    pub is_spent: bool,
    /// a field card that doesn't change anything
    pub is_no_terrain: bool,
    /// how many turns it has counted
    pub turns: u8,
    /// how often what it waits for has happened, for each player
    pub counted: [u8; 2],
    /// what was picked for it
    pub race: Option<Race>,
    pub attribute: Option<Attribute>,
    pub option: usize,
    pub zones: [Option<Spot>; 2],
    pub named: Option<CardId>,
    /// the spell or trap it works on
    pub tied_to: Option<Spot>,
    /// whose monster it was put on
    pub put_on: Option<Side>,
    /// the card that put this one on a monster, which doesn't have to be an equip card
    pub laid_by: Option<Card>,
    /// which card was put down or turned up to be used first, the older ones have a lower number
    pub since: u32,
}

impl Duel {
    pub fn monster(&self, spot: Spot) -> Option<&Monster> {
        match spot.zone {
            Zone::Monster(zone) => self[spot.side].monsters[zone].as_ref(),
            _ => None,
        }
    }

    pub(crate) fn monster_mut(&mut self, spot: Spot) -> Option<&mut Monster> {
        match spot.zone {
            Zone::Monster(zone) => self[spot.side].monsters[zone].as_mut(),
            _ => None,
        }
    }

    pub fn spell(&self, spot: Spot) -> Option<&SpellCard> {
        match spot.zone {
            Zone::Spell(zone) => self[spot.side].spells[zone].as_ref(),
            Zone::Field => self[spot.side].field.as_ref(),
            _ => None,
        }
    }

    pub(crate) fn spell_slot(&mut self, spot: Spot) -> Option<&mut Option<SpellCard>> {
        match spot.zone {
            Zone::Spell(zone) => Some(&mut self[spot.side].spells[zone]),
            Zone::Field => Some(&mut self[spot.side].field),
            _ => None,
        }
    }

    pub fn card_at(&self, spot: Spot) -> Option<Card> {
        match spot.zone {
            Zone::Hand(place) => self[spot.side].hand.get(place).copied(),
            Zone::Monster(_) => self.monster(spot).map(|monster| monster.card),
            _ => self.spell(spot).map(|spell| spell.card),
        }
    }

    /// Where this card lies on the table.
    pub fn where_is(&self, card: Card) -> Option<Spot> {
        self.table().find(|&spot| self.card_at(spot) == Some(card))
    }

    pub fn is_face_up(&self, spot: Spot) -> bool {
        self.monster(spot).is_some_and(|monster| monster.position.is_face_up()) || self.spell(spot).is_some_and(|spell| spell.face_up)
    }

    pub fn is_defending(&self, spot: Spot) -> bool {
        self.monster(spot).is_some_and(|monster| !monster.position.is_attack())
    }

    /// Whether this is a monster that lies among the spells.
    pub(crate) fn is_monster_on_another(&self, spot: Spot) -> bool {
        !matches!(spot.zone, Zone::Monster(_) | Zone::Hand(_)) && self.card_at(spot).is_some_and(|card| self.kind(card).is_monster())
    }

    /// Whether the card here counts as an equip card. Lasting traps never do.
    pub fn is_equip(&self, spot: Spot) -> bool {
        let Some(spell) = self.spell(spot) else { return false };
        match self.kind(spell.card) {
            Kind::Monster(_) => true,
            Kind::Spell(Spell::Equip) => spell.face_up,
            Kind::Trap(Trap::Lasting) => false,
            _ => spell.face_up && !spell.state.in_use && self.rules(spell.card).equip.is_some(),
        }
    }

    /// Every place on the table, the turn player's first.
    pub fn table(&self) -> impl Iterator<Item = Spot> {
        let zones = |side| {
            let monsters = (0..ZONES).map(Zone::Monster);
            monsters.chain((0..ZONES).map(Zone::Spell)).chain([Zone::Field]).map(move |zone| Spot { side, zone })
        };
        zones(self.active).chain(zones(self.active.other()))
    }

    pub fn monsters(&self) -> impl Iterator<Item = Spot> + '_ {
        [self.active, self.active.other()]
            .into_iter()
            .flat_map(|side| self[side].occupied().map(move |(zone, _)| Spot::monster(side, zone)))
    }

    pub fn spells(&self) -> impl Iterator<Item = Spot> + '_ {
        self.table().filter(|&spot| self.spell(spot).is_some())
    }

    /// The cards on the table that have this rule, whether they work or not.
    pub(crate) fn having<'a, T>(&'a self, rule: impl Fn(&'static Rules) -> Option<T> + Copy + 'a) -> impl Iterator<Item = (Spot, T)> + 'a {
        let all = self.players.with_rules(|side, zone, card| {
            let spot = Spot { side, zone };
            self.rules_there(spot, card).filter(|rules| has_rules(rules)).map(|rules| (spot, rules))
        });
        let of = move |side| all.iter().filter(move |(spot, _)| spot.side == side);
        of(self.active).chain(of(self.active.other())).filter_map(move |&(spot, rules)| Some((spot, rule(rules)?)))
    }

    /// The same for cards that work.
    pub(crate) fn working_with<'a, T: 'a>(
        &'a self,
        rule: impl Fn(&'static Rules) -> Option<T> + Copy + 'a,
    ) -> impl Iterator<Item = (Spot, T)> + 'a {
        self.having(rule).filter(|&(spot, _)| self.works(spot))
    }

    pub fn state(&self, spot: Spot) -> Option<&State> {
        self.monster(spot).map(|monster| &monster.state).or_else(|| self.spell(spot).map(|spell| &spell.state))
    }

    pub(crate) fn state_mut(&mut self, spot: Spot) -> Option<&mut State> {
        match spot.zone {
            Zone::Monster(_) => self.monster_mut(spot).map(|monster| &mut monster.state),
            _ => self.spell_slot(spot)?.as_mut().map(|spell| &mut spell.state),
        }
    }

    /// Whether what the card does while it lies there counts now.
    pub fn works(&self, spot: Spot) -> bool {
        self.is_face_up(spot) && self.state(spot).is_some_and(|state| !state.in_use && !state.negated && !state.leaving)
    }

    pub fn working(&self) -> impl Iterator<Item = Spot> + '_ {
        self.table().filter(|&spot| self.works(spot))
    }

    pub fn free_zones(&self, side: Side) -> impl Iterator<Item = usize> + '_ {
        let spots = (0..ZONES).map(move |zone| (zone, Spot::monster(side, zone)));
        spots.filter(|&(_, spot)| self.monster(spot).is_none() && self.allows(Act::UseZone(spot))).map(|(zone, _)| zone)
    }

    /// Where the next monster goes. Not where a monster was beaten in the fight that's going on, if there's another one.
    pub fn free_zone(&self, side: Side) -> Option<usize> {
        let was_beaten = |zone| self.fight().is_some_and(|fight| fight.beaten.iter().any(|&(spot, _)| spot == Spot::monster(side, zone)));
        self.free_zones(side).find(|&zone| !was_beaten(zone)).or_else(|| self.free_zones(side).next())
    }

    /// Where a spell or trap would go, if there's room.
    pub(crate) fn spell_room(&self, side: Side, card: Card) -> Option<Spot> {
        let zone = match self.kind(card) {
            Kind::Spell(Spell::Field) => Zone::Field,
            _ => Zone::Spell(self[side].spells.iter().position(Option::is_none)?),
        };
        Some(Spot { side, zone })
    }

    /// Lays a spell or trap from the hand on the table. A player has only one field card, the old one goes.
    pub(crate) fn lay_spell(&mut self, side: Side, hand: usize, face_up: bool) -> Option<Spot> {
        let spot = self.spell_room(side, self[side].hand[hand])?;
        let card = self[side].hand.remove(hand);
        if spot.zone == Zone::Field {
            self.destroy(&[spot]);
        }
        self.pay_toll(side);
        self.put_spell(spot, card, face_up)
    }

    /// Lays a spell or trap from the hand or the deck face up on the table, without using it.
    pub fn lay_open(&mut self, side: Side, card: Card) -> Option<Spot> {
        let spot = self.spell_room(side, card).filter(|_| self.leave_pile(card))?;
        self.put_spell(spot, card, true)
    }

    fn put_spell(&mut self, spot: Spot, card: Card, face_up: bool) -> Option<Spot> {
        let is_slow = matches!(self.kind(card), Kind::Spell(spell) if spell != Spell::Quick);
        let ready = !face_up && is_slow && self.allows(Act::UseAtOnce);
        let state = State { laid_by: self.kind(card).is_monster().then_some(card), ..self.new_state() };
        *self.spell_slot(spot)? = Some(SpellCard { card, face_up, ready, state });
        Some(spot)
    }

    pub(crate) fn new_state(&mut self) -> State {
        State { since: self.next_number(), ..State::default() }
    }

    /// To tell later what came first.
    pub(crate) fn next_number(&mut self) -> u32 {
        self.last_number += 1;
        self.last_number
    }

    /// Nobody knows any more which of these monsters is which, as far as they're face down.
    pub fn shuffle_set_monsters(&mut self, side: Side, cards: &[Card]) {
        let is_hidden = |monster: &Monster| monster.position == Position::Set && cards.contains(&monster.card);
        let zones: Vec<usize> = self[side].occupied().filter(|(_, monster)| is_hidden(monster)).map(|(zone, _)| zone).collect();
        let mut monsters: Vec<Monster> = zones.iter().filter_map(|&zone| self[side].monsters[zone].take()).collect();
        self.random.shuffle_monsters(&mut monsters);
        for (zone, monster) in zones.into_iter().zip(monsters) {
            self[side].monsters[zone] = Some(monster);
        }
    }
}
