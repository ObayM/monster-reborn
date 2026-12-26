use crate::card::{Attribute, Card, CardId, Kind, Race, Spell, Trap};
use crate::duel::{Duel, Event, Monster, Position, Side, SpellCard, ZONES};
use crate::effect::{Act, Group, Moment, On, Use};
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

/// Why a card leaves the table.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Leaving {
    Destroyed,
    DestroyedInBattle,
    /// destroyed by the card that negated it, so it doesn't even do what it does when it leaves
    Negated,
    Tributed,
    UsedUp,
    /// sent to the graveyard, but not destroyed
    Buried,
    /// back to its owner's hand
    ToHand,
    /// on top of its owner's deck
    ToDeck,
    /// on top of the deck of the player who doesn't have it
    ToOtherDeck,
    /// out of the duel
    Removed,
}

/// A monster that's out of the duel for a while.
#[derive(Clone, Copy)]
pub(crate) struct Away {
    card: Card,
    spot: Spot,
    position: Position,
}

impl Leaving {
    pub const ANY: &[Leaving] = &[
        Leaving::Destroyed,
        Leaving::DestroyedInBattle,
        Leaving::Negated,
        Leaving::Tributed,
        Leaving::UsedUp,
        Leaving::Buried,
        Leaving::ToHand,
        Leaving::ToDeck,
        Leaving::ToOtherDeck,
        Leaving::Removed,
    ];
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
        self.is_face_up(spot) && self.state(spot).is_some_and(|state| !state.in_use && !state.negated && !state.leaving)
    }

    pub fn working(&self) -> impl Iterator<Item = Spot> + '_ {
        self.table().filter(|&spot| self.works(spot))
    }

    /// Whether one of the cards on the table keeps this one from working.
    pub(crate) fn is_negated(&self, spot: Spot) -> bool {
        self.card_at(spot).is_some_and(|card| self.is_card_negated(card, spot))
    }

    /// The same for a card that was used here and may be gone.
    pub(crate) fn is_card_negated(&self, card: Card, spot: Spot) -> bool {
        !self.rules(card).cannot_be_negated
            && (self.negated_today.iter().any(|&group| self.is_in(group, card, spot))
                || self.table().any(|from| {
                    let negates = self.rules_at(from).and_then(|rules| rules.negates);
                    negates.is_some_and(|negates| {
                        self.is_face_up(from)
                            && self.state(from).is_some_and(|state| (!state.in_use || from.monster_zone().is_some()) && !state.leaving)
                            && negates(self, from, card, spot)
                            && !self.is_negated(from)
                    })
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

    /// Whether some card started or stopped working because of another one.
    pub(crate) fn settle_negation(&mut self) -> bool {
        let face_up = self.table().filter(|&spot| self.is_face_up(spot));
        let now: Vec<(Spot, bool)> = face_up.map(|spot| (spot, self.is_negated(spot))).collect();
        let mut has_changed = false;
        for (spot, negated) in now {
            let Some(state) = self.state_mut(spot).filter(|state| state.negated != negated) else { continue };
            state.negated = negated;
            has_changed = true;
            if let Some(works_again) = self.rules_at(spot).and_then(|rules| rules.works_again).filter(|_| !negated) {
                works_again(self, spot);
            }
        }
        has_changed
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

    /// Destroys the cards in these places at once.
    pub fn destroy(&mut self, spots: &[Spot]) {
        self.take_all_off_table(spots, Leaving::Destroyed);
    }

    /// Destroys a card that doesn't do anything any more, not even because it leaves.
    pub fn destroy_negated(&mut self, spot: Spot) {
        self.take_all_off_table(&[spot], Leaving::Negated);
    }

    /// Whether the card that does something now can't destroy the one here, because another one takes its place.
    pub(crate) fn has_decoy(&self, spot: Spot) -> bool {
        let decoy = self.working_link().and_then(|link| link.decoy);
        let is_trap = self.spell(spot).is_some_and(|spell| matches!(self.kind(spell.card), Kind::Trap(_)));
        is_trap && decoy.is_some_and(|decoy| decoy.side == spot.side && decoy != spot)
    }

    /// Their owners take these cards back to the hand.
    pub fn return_to_hand(&mut self, spots: &[Spot]) {
        self.take_all_off_table(spots, Leaving::ToHand);
    }

    /// Sends these cards to the graveyard without destroying them.
    pub fn send_to_graveyard(&mut self, spots: &[Spot]) {
        self.take_all_off_table(spots, Leaving::Buried);
    }

    /// Puts cards on top of their owners' decks. Whether they all got there.
    pub fn return_to_deck(&mut self, spots: &[Spot]) -> bool {
        let can_leave = spots.iter().all(|&spot| self.can_leave(spot, Leaving::ToDeck));
        self.take_all_off_table(spots, Leaving::ToDeck);
        can_leave
    }

    /// Hides the card that's being used in the opponent's deck, for when they draw it.
    pub fn plant(&mut self, by: &Use) {
        let Some(spot) = by.spot.filter(|_| self.is_there(by)) else { return };
        let other = spot.side.other();
        self[other].planted.push(by.card);
        self.take_all_off_table(&[spot], Leaving::ToOtherDeck);
        self.shuffle_deck(other);
    }

    /// Takes a card on the table out of the duel.
    pub fn remove_at(&mut self, spot: Spot) {
        self.take_all_off_table(&[spot], Leaving::Removed);
    }

    /// The same for a monster that comes back later. Its zone stays free for it.
    pub fn send_away(&mut self, spot: Spot) {
        let Some(away) = self.monster(spot).map(|monster| Away { card: monster.card, spot, position: monster.position }) else { return };
        self.remove_at(spot);
        self.away.retain(|other| other.card != away.card);
        self.away.push(away);
    }

    fn is_kept_away(&self, away: &Away) -> bool {
        self[away.card.owner].removed.contains(&away.card)
    }

    pub(crate) fn is_kept_free(&self, zone: Spot) -> bool {
        self.away.iter().any(|away| away.spot == zone && self.is_kept_away(away))
    }

    /// It lies as it did before. That's no summon.
    pub fn come_back(&mut self, card: Card) {
        let Some(place) = self.away.iter().position(|away| away.card == card) else { return };
        let away = self.away.remove(place);
        if !self.is_kept_away(&away) || !self.leave_pile(card) {
            return;
        }
        if let Zone::Monster(zone) = away.spot.zone {
            let state = self.new_state();
            self[away.spot.side].monsters[zone] = Some(Monster::new(card, away.spot.side, away.position, state));
        }
    }

    fn take_all_off_table(&mut self, spots: &[Spot], why: Leaving) {
        let is_safe = |spot| why == Leaving::Destroyed && self.has_decoy(spot);
        let spots: Vec<Spot> = spots.iter().copied().filter(|&spot| self.can_leave(spot, why) && !is_safe(spot)).collect();
        if spots.is_empty() {
            return;
        }
        self.mark_leaving(&spots);
        self.leave_together(|duel| {
            for spot in duel.table().filter(|spot| spots.contains(spot)) {
                duel.take_off_table(spot, why, &spots);
            }
        });
    }

    pub fn tribute(&mut self, spot: Spot) {
        self.mark_leaving(&[spot]);
        self.leave_together(|duel| duel.take_off_table(spot, Leaving::Tributed, &[]));
    }

    /// Whether the effects of cards that leave can start is settled while all of them are still there.
    fn leave_together(&mut self, all: impl FnOnce(&mut Duel)) {
        self.before_leaving = Some(Box::new(self.clone()));
        self.together(all);
        self.before_leaving = None;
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

    pub fn destroy_where(&mut self, which: impl Fn(&Duel, Spot) -> bool) {
        let spots: Vec<Spot> = self.table().filter(|&spot| which(self, spot)).collect();
        self.destroy(&spots);
    }

    /// Takes a card off the table and destroys the cards equipped to it. Those among `later` have their own turn.
    pub(crate) fn take_off_table(&mut self, spot: Spot, why: Leaving, later: &[Spot]) {
        let Some(card) = self.card_at(spot).filter(|_| self.can_leave(spot, why)) else { return };
        let mut along: Vec<Spot> = match self.rules_at(spot).and_then(|rules| rules.takes_along) {
            Some(takes_along) => self.table().filter(|&other| other != spot && takes_along(self, spot, other, why)).collect(),
            None => Vec::new(),
        };
        along.retain(|other| !later.contains(other));
        self.mark_leaving(&[&[spot], &along[..]].concat());
        let monster = self.monster(spot).cloned();
        self.put_away(spot, card, monster, why, later);
        for other in along {
            self.take_off_table(other, Leaving::Destroyed, later);
        }
    }

    /// A card that was used already goes to the graveyard when the chain is over, nowhere else.
    fn can_leave(&self, spot: Spot, why: Leaving) -> bool {
        self.card_at(spot).is_some_and(|card| {
            if why != Leaving::Tributed && self.is_out_of_reach(spot) {
                return false;
            }
            !matches!(why, Leaving::ToHand | Leaving::ToDeck | Leaving::ToOtherDeck | Leaving::Removed)
                || !self.used_up.contains(&(spot, card))
        })
    }

    /// What these cards do doesn't count any more when they leave.
    fn mark_leaving(&mut self, spots: &[Spot]) {
        for &spot in spots {
            if let Some(state) = self.state_mut(spot) {
                state.leaving = true;
            }
        }
        self.settle_negation();
    }

    fn empty(&mut self, spot: Spot) {
        if let Zone::Monster(zone) = spot.zone {
            self[spot.side].monsters[zone] = None;
        } else if let Some(slot) = self.spell_slot(spot) {
            *slot = None;
        }
    }

    /// Sends a card from the table where it goes. What it does then still finds it in its place.
    pub(crate) fn put_away(&mut self, spot: Spot, card: Card, monster: Option<Monster>, why: Leaving, later: &[Spot]) {
        self.untie(spot);
        let is_token = self.rules(card).is_token;
        let is_buried = match why {
            Leaving::ToHand | Leaving::ToDeck | Leaving::ToOtherDeck | Leaving::Removed if is_token => false,
            Leaving::ToHand => {
                self.add_to_hand(card.owner, card);
                false
            }
            Leaving::ToDeck => {
                self.add_to_deck_top(card);
                false
            }
            Leaving::ToOtherDeck => {
                self.forget_spared(card);
                self[spot.side.other()].deck.push_front(card);
                false
            }
            Leaving::Removed => {
                self.remove(card);
                false
            }
            _ => {
                self.events.push(match why {
                    Leaving::Buried => Event::SentAway { spot, card },
                    Leaving::Tributed => Event::Tributed { spot, card },
                    Leaving::UsedUp => Event::UsedUp { spot, card },
                    _ => Event::Destroyed { spot, card },
                });
                let is_buried = self.bury(card);
                self[card.owner].lost_monster |= is_buried && spot.side == card.owner && spot.monster_zone().is_some();
                is_buried && why != Leaving::Negated
            }
        };
        if is_buried {
            let is_open = monster.as_ref().is_some_and(|monster| monster.position.is_face_up());
            let is_lost = why == Leaving::DestroyedInBattle || why == Leaving::Destroyed && self.is_done_to(card.owner);
            if is_open && is_lost && spot.side == card.owner {
                self.lost_monsters.push(card);
            }
            let was_spent = monster.as_ref().is_some_and(|monster| monster.state.is_spent);
            for (_, effect) in self.rules(card).on.iter().filter(|(on, _)| *on == On::LeftTable) {
                self.queue(Use { was_spent, ..Use::new(card, card.owner, None, effect) });
            }
        }
        if monster.as_ref().is_some_and(|monster| monster.position.is_face_up()) && !is_token {
            for (_, effect) in self.rules(card).on.iter().filter(|(on, _)| *on == On::Left) {
                self.queue(Use::new(card, card.owner, None, effect));
            }
        }
        match why {
            Leaving::UsedUp => {}
            _ if is_token && why != Leaving::DestroyedInBattle => {}
            Leaving::DestroyedInBattle => {
                if is_buried {
                    self[card.owner].fallen.push(card);
                    self.trigger(On::BeatenInBattle, card, card.owner, None);
                }
                let position = monster.as_ref().map_or(Position::Attack, |monster| monster.position);
                self.happened(Moment::DestroyedInBattle { card, from: spot, position });
            }
            _ => {
                let by = self.who_acts().unwrap_or(spot.side);
                self.happened(Moment::LeftTable { card, from: spot, by, is_buried });
            }
        }
        self.empty(spot);
        for tie in monster.into_iter().flat_map(|monster| monster.ties) {
            let gone = match tie {
                Tie::Equip(equip) => equip,
                Tie::Card(card) | Tie::Hold(card) if self.goes_with(card, why) => card,
                _ => continue,
            };
            if !later.contains(&gone) {
                self.take_off_table(gone, Leaving::Destroyed, later);
            }
        }
        for tied in self.spells().filter(|&other| self.state(other).is_some_and(|state| state.tied_to == Some(spot))).collect::<Vec<_>>() {
            if self.goes_with(tied, why) && !later.contains(&tied) {
                self.take_off_table(tied, Leaving::Destroyed, later);
            } else if let Some(state) = self.state_mut(tied) {
                state.tied_to = None;
            }
        }
    }

    fn goes_with(&self, spot: Spot, why: Leaving) -> bool {
        let is_negated = self.state(spot).is_none_or(|state| state.negated);
        self.rules_at(spot).is_some_and(|rules| rules.equip.is_some() || !is_negated && rules.goes_with.contains(&why))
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
}
