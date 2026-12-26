use crate::card::{Card, Kind, Stats};
use crate::duel::{Duel, Event, Monster, Player, Position, Side, ZONES};
use crate::effect::{Act, How, Moment, On, Use};
use crate::question::{Ask, Choice};
use crate::table::{Leaving, Spot, Zone};

/// What cards do to the duel.
impl Duel {
    pub fn draw_cards(&mut self, side: Side, count: usize) {
        for _ in 0..count {
            self.draw(side);
        }
    }

    /// Damage by a card, not in battle.
    pub fn damage(&mut self, side: Side, amount: u16) {
        if amount > 0 {
            self.lose_life(side, amount);
            self.happened(Moment::Damage(side));
        }
    }

    pub fn gain_life(&mut self, side: Side, amount: u16) {
        if amount > 0 {
            self[side].life = self[side].life.saturating_add(amount);
            self.events.push(Event::GainedLife { side, amount });
            self.happened(Moment::GainedLife(side));
        }
    }

    /// A number below the limit: a die is `roll(6) + 1`, a coin `roll(2)` with 0 for heads.
    pub fn roll(&mut self, limit: usize) -> usize {
        let value = self.random.roll(limit);
        self.events.push(Event::Rolled { limit, value });
        value
    }

    /// Lets a player take a monster that fits from their deck.
    pub fn search_deck(&mut self, by: &Use, fits: impl Fn(Stats) -> bool) {
        let found = self.monsters_in_deck(by.user, fits);
        if found.is_empty() {
            return self.shuffle_deck(by.user);
        }
        self.ask_card(by.user, by, found, |duel, by, card| {
            duel.deck_to_hand(by.user, card);
            duel.shuffle_deck(by.user);
        });
    }

    /// Lets a player summon a monster that fits from their deck, in attack position.
    pub fn summon_from_deck(&mut self, by: &Use, fits: impl Fn(Stats) -> bool) {
        let found = self.monsters_in_deck(by.user, fits);
        if found.is_empty() || self[by.user].free_zone().is_none() || !self.allows(Act::SpecialSummon(by.user)) {
            return;
        }
        self.ask_yes_or_no(by.user, by, move |duel, by, yes| {
            if yes {
                duel.ask_card(by.user, by, found.clone(), |duel, by, card| {
                    duel.special_summon(by.user, card, Position::Attack);
                    duel.shuffle_deck(by.user);
                });
            }
        });
    }

    fn monsters_in_deck(&self, side: Side, fits: impl Fn(Stats) -> bool) -> Vec<Card> {
        let fits = |&card: &Card| matches!(self.kind(card), Kind::Monster(stats) if fits(stats));
        self[side].deck.iter().copied().filter(fits).collect()
    }

    /// Takes the topmost of the same cards, whichever was picked.
    pub fn deck_to_hand(&mut self, side: Side, card: Card) {
        let place = self[side].deck.iter().position(|other| other.id == card.id);
        if let Some(card) = place.and_then(|place| self[side].deck.remove(place)) {
            self.add_to_hand(side, card);
        }
    }

    pub fn graveyard_to_hand(&mut self, card: Card) {
        if self[card.owner].graveyard.contains(&card) && self.leave_pile(card) {
            self.add_to_hand(card.owner, card);
        }
    }

    pub fn graveyard_to_deck_top(&mut self, card: Card) {
        if self[card.owner].graveyard.contains(&card) && self.leave_pile(card) {
            self[card.owner].deck.push_front(card);
        }
    }

    /// The other player saw it, so the hand is shuffled.
    pub(crate) fn add_to_hand(&mut self, side: Side, card: Card) {
        self[side].hand.push(card);
        self[side].shuffle_hand = true;
        self.events.push(Event::ToHand { side, card });
    }

    /// Takes a card out of whichever pile or hand it's in.
    fn leave_pile(&mut self, card: Card) -> bool {
        self.players.iter_mut().any(|player| {
            if let Some(place) = player.deck.iter().position(|&other| other == card) {
                return player.deck.remove(place).is_some();
            }
            let Player { hand, graveyard, removed, fusions, .. } = player;
            [hand, graveyard, removed, fusions].into_iter().any(|pile| {
                let place = pile.iter().position(|&other| other == card);
                place.map(|place| pile.remove(place)).is_some()
            })
        })
    }

    pub fn shuffle_deck(&mut self, side: Side) {
        let player = &mut self.players[side as usize];
        self.random.shuffle_cards(player.deck.make_contiguous());
        self.events.push(Event::ShuffledDeck { side });
    }

    /// Brings a monster back to this player's side, in the position they pick.
    pub fn revive(&mut self, by: &Use, card: Card) {
        if self[by.user].free_zone().is_some() && self[card.owner].graveyard.contains(&card) {
            self.ask_position(by.user, by, card, move |duel, by, position| duel.special_summon(by.user, card, position));
        }
    }

    /// Summons a monster from the hand, the deck or a pile, if there's room.
    pub fn special_summon(&mut self, side: Side, card: Card, position: Position) {
        let Some(zone) = self[side].free_zone() else { return };
        if self.leave_pile(card) {
            self.put_monster(Spot { side, zone: Zone::Monster(zone) }, card, position, How::Special);
        }
    }

    pub(crate) fn put_monster(&mut self, spot: Spot, card: Card, position: Position, how: How) {
        let Zone::Monster(zone) = spot.zone else { return };
        let state = self.new_state();
        let monster = Monster {
            card,
            position,
            home: spot.side,
            position_locked: true,
            has_attacked: false,
            more_attacks: 0,
            ties: Vec::new(),
            state,
        };
        self[spot.side].monsters[zone] = Some(monster);
        if position == Position::Set {
            self.events.push(Event::Set { spot, card });
            self.happened(Moment::Set(spot));
        } else {
            self.events.push(Event::Summoned { spot, card, how });
            self.happened(Moment::Summoned { spot, card, how });
            self.trigger(On::Summoned, card, spot.side, Some(spot));
        }
    }

    /// Turns a face-down monster up without changing its position, and its flip effect starts.
    pub fn flip_up(&mut self, spot: Spot) {
        if let Some(card) = self.card_at(spot).filter(|_| self.monster(spot).is_some() && !self.is_face_up(spot)) {
            self.turn_up_as_it_lies(spot);
            self.start_flip_effect(card, spot);
        }
    }

    pub(crate) fn turn_up(&mut self, spot: Spot, position: Position) {
        if let Some(monster) = self.monster_mut(spot) {
            monster.position = position;
            let card = monster.card;
            self.events.push(Event::TurnedUp { spot, card, position });
        }
    }

    pub(crate) fn turn_up_as_it_lies(&mut self, spot: Spot) {
        if let Some(position) = self.monster(spot).map(|monster| monster.position.face_up()) {
            self.turn_up(spot, position);
        }
    }

    /// Switches a monster between attack and defense position.
    pub fn change_position(&mut self, spot: Spot) {
        let Some(monster) = self.monster(spot) else { return };
        self.switch_to(
            spot,
            match monster.position {
                Position::Attack => Position::Defense,
                Position::Defense => Position::Attack,
                Position::Set => Position::SetInAttack,
                Position::SetInAttack => Position::Set,
            },
        );
    }

    /// Lays a monster the other way. This doesn't start a flip effect.
    pub fn switch_to(&mut self, spot: Spot, position: Position) {
        let Some(monster) = self.monster_mut(spot) else { return };
        monster.position = position;
        let card = monster.card;
        self.events.push(Event::ChangedPosition { spot, position });
        if position.is_face_up() {
            self.trigger(if position.is_attack() { On::ToAttack } else { On::ToDefense }, card, spot.side, Some(spot));
        }
    }

    pub(crate) fn start_flip_effect(&mut self, card: Card, spot: Spot) {
        if let Some(effect) = &self.rules(card).flip {
            self.queue(Use::new(card, spot.side, Some(spot), effect));
        }
    }

    /// The monsters a player could give up.
    pub fn possible_tributes(&self, side: Side) -> Vec<Spot> {
        (0..ZONES).map(|zone| Spot::monster(side, zone)).filter(|&spot| self.can_tribute(spot)).collect()
    }

    /// Has a player give up a monster, if they can.
    pub fn ask_tribute(&mut self, side: Side, by: &Use) {
        let spots = self.possible_tributes(side);
        if !spots.is_empty() {
            self.ask_for(side, by, Ask::Tribute(spots), |duel, _, choice| {
                if let Choice::Spot(spot) = choice {
                    duel.together(|duel| duel.take_off_table(spot, Leaving::Tributed, &[]));
                }
            });
        }
    }
}
