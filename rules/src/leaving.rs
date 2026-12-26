//! Cards that leave the table.
use crate::card::{Card, Kind};
use crate::duel::{Duel, Event, Monster, Position};
use crate::effect::{Moment, Use};
use crate::rules::On;
use crate::table::{Spot, Zone};
use crate::ties::Tie;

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

/// A monster that's out of the duel for a while.
#[derive(Clone, Copy)]
pub(crate) struct Away {
    card: Card,
    spot: Spot,
    position: Position,
}

impl Duel {
    /// Destroys the cards in these places at once.
    pub fn destroy(&mut self, spots: &[Spot]) {
        self.take_all_off_table(spots, Leaving::Destroyed);
    }

    pub fn destroy_where(&mut self, which: impl Fn(&Duel, Spot) -> bool) {
        let spots: Vec<Spot> = self.table().filter(|&spot| which(self, spot)).collect();
        self.destroy(&spots);
    }

    /// Destroys a card that doesn't do anything any more, not even because it leaves.
    pub fn destroy_negated(&mut self, spot: Spot) {
        self.take_all_off_table(&[spot], Leaving::Negated);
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

    pub fn tribute(&mut self, spot: Spot) {
        self.mark_leaving(&[spot]);
        self.leave_together(|duel| duel.take_off_table(spot, Leaving::Tributed, &[]));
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

    /// Whether the card that does something now can't destroy the one here, because another one takes its place.
    pub(crate) fn has_decoy(&self, spot: Spot) -> bool {
        let decoy = self.working_link().and_then(|link| link.decoy);
        let is_trap = self.spell(spot).is_some_and(|spell| matches!(self.kind(spell.card), Kind::Trap(_)));
        is_trap && decoy.is_some_and(|decoy| decoy.side == spot.side && decoy != spot)
    }

    /// Whether the effects of cards that leave can start is settled while all of them are still there.
    fn leave_together(&mut self, all: impl FnOnce(&mut Duel)) {
        self.before_leaving = Some(Box::new(self.clone()));
        self.together(all);
        self.before_leaving = None;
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
}
