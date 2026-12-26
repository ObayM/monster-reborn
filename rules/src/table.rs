use crate::card::{Card, Kind, Spell};
use crate::duel::{Duel, Event, Monster, Side, SpellCard, ZONES};
use crate::effect::{Moment, Nature, On, Use};
use crate::ties::Tie;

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
    /// how many turns it has counted
    pub turns: u8,
    /// what was picked for it
    pub declared: Option<Nature>,
    /// which card was put down first, the older ones have a lower number
    pub since: u32,
}

/// Why a card leaves the table.
#[derive(Clone, Copy, PartialEq, Eq)]
pub(crate) enum Leaving {
    Destroyed,
    DestroyedInBattle,
    /// destroyed by the card that negated it, so it doesn't even do what it does when it leaves
    Negated,
    Tributed,
    UsedUp,
    /// back to its owner's hand
    ToHand,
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

    pub fn is_face_up(&self, spot: Spot) -> bool {
        self.monster(spot).is_some_and(|monster| monster.position.is_face_up()) || self.spell(spot).is_some_and(|spell| spell.face_up)
    }

    pub fn is_defending(&self, spot: Spot) -> bool {
        self.monster(spot).is_some_and(|monster| !monster.position.is_attack())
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
        self.table().filter(|&spot| self.monster(spot).is_some())
    }

    pub fn spells(&self) -> impl Iterator<Item = Spot> + '_ {
        self.table().filter(|&spot| self.spell(spot).is_some())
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
        self.is_face_up(spot) && self.state(spot).is_some_and(|state| !state.in_use && !state.negated)
    }

    pub fn working(&self) -> impl Iterator<Item = Spot> + '_ {
        self.table().filter(|&spot| self.works(spot))
    }

    /// Whether one of the cards on the table keeps this one from working.
    pub(crate) fn is_negated(&self, spot: Spot) -> bool {
        self.table().any(|from| {
            let negates = self.rules_at(from).and_then(|rules| rules.negates);
            negates.is_some_and(|negates| {
                self.is_face_up(from)
                    && self.state(from).is_some_and(|state| !state.in_use)
                    && negates(self, from, spot)
                    && !self.is_negated(from)
            })
        })
    }

    /// Whether some card started or stopped working because of another one.
    pub(crate) fn settle_negation(&mut self) -> bool {
        let face_up = self.table().filter(|&spot| self.is_face_up(spot));
        let now: Vec<(Spot, bool)> = face_up.map(|spot| (spot, self.is_negated(spot))).collect();
        let mut has_changed = false;
        for (spot, negated) in now {
            if let Some(state) = self.state_mut(spot) {
                has_changed |= state.negated != negated;
                state.negated = negated;
            }
        }
        has_changed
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
        let ready = !face_up && matches!(self.kind(card), Kind::Spell(spell) if spell != Spell::Quick);
        let state = self.new_state();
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

    /// Destroys the cards in these places at once.
    pub fn destroy(&mut self, spots: &[Spot]) {
        self.take_all_off_table(spots, Leaving::Destroyed);
    }

    /// Their owners take these cards back to the hand.
    pub fn return_to_hand(&mut self, spots: &[Spot]) {
        self.take_all_off_table(spots, Leaving::ToHand);
    }

    fn take_all_off_table(&mut self, spots: &[Spot], why: Leaving) {
        if spots.iter().all(|&spot| self.card_at(spot).is_none()) {
            return;
        }
        self.together(|duel| {
            for spot in duel.table().filter(|spot| spots.contains(spot)) {
                duel.take_off_table(spot, why, spots);
            }
        });
    }

    pub fn destroy_where(&mut self, which: impl Fn(&Duel, Spot) -> bool) {
        let spots: Vec<Spot> = self.table().filter(|&spot| which(self, spot)).collect();
        self.destroy(&spots);
    }

    /// Takes a card off the table and destroys the cards equipped to it. Those among `later` have their own turn.
    pub(crate) fn take_off_table(&mut self, spot: Spot, why: Leaving, later: &[Spot]) {
        let Some(card) = self.card_at(spot) else { return };
        // it was used and goes to the graveyard when the chain is over
        if why == Leaving::ToHand && self.used_up.contains(&(spot, card)) {
            return;
        }
        let mut ties = Vec::new();
        if let Zone::Monster(zone) = spot.zone {
            ties = self[spot.side].monsters[zone].take().map(|monster| monster.ties).unwrap_or_default();
        } else {
            self.untie(spot);
            if let Some(slot) = self.spell_slot(spot) {
                *slot = None;
            }
        }
        self.put_away(spot, card, ties, why, later);
    }

    /// The rest of a card leaving the table, once its place is empty.
    pub(crate) fn put_away(&mut self, spot: Spot, card: Card, ties: Vec<Tie>, why: Leaving, later: &[Spot]) {
        if why == Leaving::ToHand {
            self.add_to_hand(card.owner, card);
        } else {
            self.bury(card);
            self.events.push(match why {
                Leaving::Tributed => Event::Tributed { spot, card },
                Leaving::UsedUp => Event::UsedUp { spot, card },
                _ => Event::Destroyed { spot, card },
            });
            if why != Leaving::Negated {
                self.trigger(On::LeftTable, card, card.owner, None);
            }
            if why == Leaving::DestroyedInBattle {
                self.trigger(On::BeatenInBattle, card, card.owner, None);
                self.happened(Moment::DestroyedInBattle(card));
            } else if why != Leaving::UsedUp {
                self.happened(Moment::LeftTable(card));
            }
        }
        for tie in ties {
            if let Tie::Equip(equip) = tie {
                if !later.contains(&equip) {
                    self.take_off_table(equip, Leaving::Destroyed, later);
                }
            }
        }
    }

    /// Puts a card in its owner's graveyard.
    pub(crate) fn bury(&mut self, card: Card) {
        self[card.owner].graveyard.push(card);
        self.trigger(On::Buried, card, card.owner, None);
    }

    /// Starts what the card does when this happens to it.
    pub(crate) fn trigger(&mut self, on: On, card: Card, user: Side, spot: Option<Spot>) {
        for (_, effect) in self.rules(card).on.iter().filter(|(when, _)| *when == on) {
            self.queue(Use::new(card, user, spot, effect));
        }
    }
}
