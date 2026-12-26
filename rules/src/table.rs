use crate::card::{Card, Kind, Spell, Stats};
use crate::duel::{Duel, Event, Monster, Position, Side, SpellCard, ZONES};
use crate::effect::{Moment, Use};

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

/// Why a card leaves the table.
#[derive(Clone, Copy, PartialEq, Eq)]
pub(crate) enum Leaving {
    Destroyed,
    DestroyedInBattle,
    /// destroyed by the card that negated it, so it doesn't even do what it does when it leaves
    Negated,
    Tributed,
    UsedUp,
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
        self.monster(spot).is_some_and(|monster| monster.position != Position::Set) || self.spell(spot).is_some_and(|spell| spell.face_up)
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

    /// The spells and traps whose lasting effects count now.
    pub fn working(&self) -> impl Iterator<Item = Spot> + '_ {
        self.spells().filter(|&spot| self.spell(spot).is_some_and(SpellCard::works))
    }

    /// What a monster on the table is worth now, with everything other cards add.
    pub fn stats(&self, spot: Spot) -> Stats {
        let Some(monster) = self.monster(spot) else { return Stats::default() };
        let mut stats = self.printed(monster.card);
        if monster.position == Position::Set {
            return stats;
        }
        let (mut attack, mut defense) = (stats.attack as i32, stats.defense as i32);
        let equips = monster.equips.iter().filter(|&&equip| self.spell(equip).is_some_and(SpellCard::works));
        let boosts = equips.filter_map(|&equip| self.rules_at(equip)?.equip.map(|equip| (equip.boost)(self, spot)));
        let lasting = self.working().filter_map(|from| self.rules_at(from)?.boost.map(|boost| boost(self, from, spot)));
        for (more_attack, more_defense) in boosts.chain(lasting) {
            attack += more_attack;
            defense += more_defense;
        }
        stats.attack = attack.clamp(0, u16::MAX as i32) as u16;
        stats.defense = defense.clamp(0, u16::MAX as i32) as u16;
        stats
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
        *self.spell_slot(spot)? = Some(SpellCard { card, face_up, ready, in_use: false });
        Some(spot)
    }

    /// Destroys the cards in these places at once.
    pub fn destroy(&mut self, spots: &[Spot]) {
        if spots.iter().all(|&spot| self.card_at(spot).is_none()) {
            return;
        }
        self.together(|duel| {
            for spot in duel.table().filter(|spot| spots.contains(spot)) {
                duel.take_off_table(spot, Leaving::Destroyed, spots);
            }
        });
    }

    pub fn destroy_where(&mut self, which: impl Fn(&Duel, Spot) -> bool) {
        let spots: Vec<Spot> = self.table().filter(|&spot| which(self, spot)).collect();
        self.destroy(&spots);
    }

    /// Sends a card from the table to its owner's graveyard and destroys the cards equipped to it. Those among
    /// `later` have their own turn.
    pub(crate) fn take_off_table(&mut self, spot: Spot, why: Leaving, later: &[Spot]) {
        let Some(card) = self.card_at(spot) else { return };
        let mut equips = Vec::new();
        if let Zone::Monster(zone) = spot.zone {
            equips = self[spot.side].monsters[zone].take().map(|monster| monster.equips).unwrap_or_default();
        } else {
            self.unequip(spot);
            if let Some(slot) = self.spell_slot(spot) {
                *slot = None;
            }
        }
        self.bury(spot, card, equips, why, later);
    }

    /// The rest of a card leaving the table, once its place is empty.
    pub(crate) fn bury(&mut self, spot: Spot, card: Card, equips: Vec<Spot>, why: Leaving, later: &[Spot]) {
        self[card.owner].graveyard.push(card);
        self.events.push(match why {
            Leaving::Tributed => Event::Tributed { spot, card },
            Leaving::UsedUp => Event::UsedUp { spot, card },
            _ => Event::Destroyed { spot, card },
        });
        if why != Leaving::Negated {
            if let Some(effect) = &self.rules(card).left_table {
                self.queue(Use::new(card, card.owner, None, effect));
            }
        }
        self.happened(if why == Leaving::DestroyedInBattle { Moment::DestroyedInBattle(card) } else { Moment::LeftTable(card) });
        for equip in equips.into_iter().filter(|equip| !later.contains(equip)) {
            self.take_off_table(equip, Leaving::Destroyed, later);
        }
    }

    pub fn can_equip(&self, equip: Card, monster: Spot) -> bool {
        self.monster(monster).is_some()
            && self.is_face_up(monster)
            && self.rules(equip).equip.is_some_and(|rule| (rule.fits)(self, monster))
    }

    /// Puts the equip card that's being used on its target. Without one it's used up.
    pub fn equip(&mut self, by: &Use) {
        let Some(equip) = by.spot.filter(|_| self.is_there(by)) else { return };
        match self.target(by).filter(|&monster| self.can_equip(by.card, monster)) {
            Some(monster) => {
                if let Some(equipped) = self.monster_mut(monster) {
                    equipped.equips.push(equip);
                    self.events.push(Event::Equipped { equip, monster });
                }
            }
            None => {
                if let Some(link) = self.chain.last_mut() {
                    link.is_used_up = true;
                }
            }
        }
    }

    fn unequip(&mut self, equip: Spot) {
        for monster in self.players.iter_mut().flat_map(|player| player.monsters.iter_mut().flatten()) {
            monster.equips.retain(|&other| other != equip);
        }
    }

    /// Equips stay only on a face-up monster they fit.
    pub(crate) fn settle_equips(&mut self) {
        let spots: Vec<Spot> = self.monsters().filter(|&spot| self.monster(spot).is_some_and(|m| !m.equips.is_empty())).collect();
        for spot in spots {
            let equips = self.monster(spot).map(|monster| monster.equips.clone()).unwrap_or_default();
            for equip in equips {
                if !self.card_at(equip).is_some_and(|card| self.can_equip(card, spot)) {
                    self.destroy(&[equip]);
                }
            }
        }
    }
}
