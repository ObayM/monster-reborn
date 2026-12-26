use crate::card::{Card, Frame};
use crate::duel::{Duel, Event, Player, Side};
use crate::effect::{Moment, Use};
use crate::marks::PlayerMark;
use crate::rules::{Act, On};
use crate::table::{Spot, Zone};

/// Cards that go between hands, decks, graveyards and out of the duel.
impl Duel {
    pub fn draw_cards(&mut self, side: Side, count: usize) {
        if count > 0 {
            for _ in 0..count {
                self.draw(side);
            }
            self.trigger_all(On::OpponentDrew, side.other(), Some(Moment::Drew(side)));
            self.happened(Moment::Drew(side));
        }
    }

    /// The card, if it stays in the hand.
    pub(crate) fn draw(&mut self, side: Side) -> Option<Card> {
        let Some(card) = self[side].deck.pop_front() else {
            self[side].out_of_cards = true;
            return None;
        };
        self[side].hand.push(card);
        self.note(Event::Drew { side, card });
        if self.has_mark(side, PlayerMark::LosesStrongMonsters) {
            self[side].shuffle_hand = true;
            if self.printed(card).attack >= 1500 {
                self.throw_away(card);
                return None;
            }
        }
        if !self.can_pick(side, card) {
            if self.allows(Act::Use(card)) {
                self.trigger(On::Drawn, card, side, None);
            } else {
                self[side].planted.retain(|&planted| planted != card);
            }
        }
        Some(card)
    }

    /// What both players pay to use or set a card from the hand.
    pub(crate) fn hand_toll(&self) -> u16 {
        self.working_with(|rules| Some(rules.hand_toll).filter(|&toll| toll > 0)).map(|(_, toll)| toll).sum()
    }

    pub(crate) fn toll(&self, by: &Use) -> u16 {
        if matches!(by.spot, Some(Spot { zone: Zone::Hand(_), .. })) {
            self.hand_toll()
        } else {
            0
        }
    }

    pub(crate) fn pay_toll(&mut self, side: Side) {
        let toll = self.hand_toll();
        if toll > 0 {
            self.lose_life(side, toll);
        }
    }

    /// Whether the player can play this card from the hand at all.
    pub fn can_play(&self, side: Side, card: Card) -> bool {
        !self.rules(card).is_unplayable && self[side].life > self.hand_toll()
    }

    pub(crate) fn pay_for_stolen(&mut self, side: Side, card: Card) {
        if self.has_mark(side, PlayerMark::Stole(card)) {
            self.damage(side, 2000);
        }
    }

    pub(crate) fn discard_as_cost(&mut self, side: Side, hand: usize) {
        if let Some(&card) = self[side].hand.get(hand) {
            self.discard(side, hand);
            self.pay_for_stolen(side, card);
        }
    }

    pub fn discard(&mut self, side: Side, hand: usize) {
        if hand >= self[side].hand.len() {
            return;
        }
        let card = self[side].hand.remove(hand);
        let discarded = Event::Discarded { side, card };
        self.events.push(discarded);
        if self.lose(side, card) && card.owner == side {
            self.trigger(On::Discarded, card, side, None);
        }
        self.watch(discarded);
        self.happened(Moment::Discarded(side));
    }

    pub fn discard_all(&mut self, side: Side) {
        while !self[side].hand.is_empty() {
            self.discard(side, 0);
        }
    }

    pub fn discard_at_random(&mut self, side: Side) {
        if let Some(hand) = self.random_in_hand(side) {
            self.discard(side, hand);
        }
    }

    pub fn random_in_hand(&mut self, side: Side) -> Option<usize> {
        let count = self[side].hand.len();
        (count > 0).then(|| self.roll(count))
    }

    /// The top cards of a deck go to the graveyard.
    pub fn discard_from_deck(&mut self, side: Side, count: usize) {
        for _ in 0..count {
            let Some(card) = self[side].deck.pop_front() else { break };
            if self.lose(side, card) {
                self.trigger(On::DiscardedFromDeck, card, side, None);
            }
        }
        self.happened(Moment::DiscardedFromDeck(side));
    }

    /// Not as a discard.
    pub fn hand_to_graveyard(&mut self, card: Card) {
        if self.leave_pile(card) {
            self.bury(card);
        }
    }

    /// Not as a discard.
    pub fn deck_to_graveyard(&mut self, side: Side, card: Card) {
        if self.leave_pile(card) {
            self.bury(card);
            self.happened(Moment::DiscardedFromDeck(side));
        }
    }

    /// A card that was just given up for a fusion, if it got to the graveyard.
    pub fn count_as_material(&mut self, card: Card) {
        if self.is_in_graveyard(card) {
            self.materials.push(card);
        }
    }

    pub fn was_material(&self, card: Card) -> bool {
        self.materials.contains(&card)
    }

    /// A monster that's only special summoned was out the way it's meant to be.
    pub fn summoned_properly(&mut self, card: Card) {
        self.revivable.push(card);
    }

    pub fn was_summoned_properly(&self, card: Card) -> bool {
        self.revivable.contains(&card)
    }

    /// What's forgotten about a card that goes back to a hand or a deck. Whether it's a fusion monster, which goes
    /// to the fusion pile instead.
    fn goes_back(&mut self, card: Card) -> bool {
        self.forget_spared(card);
        self.revivable.retain(|&other| other != card);
        let is_fusion = self.printed(card).frame == Frame::Fusion;
        if is_fusion {
            self[card.owner].fusions.push(card);
        }
        is_fusion
    }

    pub fn remove_from_deck(&mut self, side: Side, count: usize) {
        for _ in 0..count {
            if let Some(card) = self[side].deck.pop_front() {
                self.remove(card);
            }
        }
    }

    /// How many cards the player holds besides the one being used.
    pub fn hand_besides(&self, by: &Use) -> usize {
        let is_from_hand = matches!(by.spot, Some(Spot { zone: Zone::Hand(_), .. }));
        self[by.user].hand.len() - is_from_hand as usize
    }

    pub(crate) fn fitting_in_hand(&self, by: &Use, fits: fn(&Duel, Card) -> bool) -> Vec<Spot> {
        let hand =
            self[by.user].hand.iter().enumerate().filter(|(_, &card)| card != by.card && self.can_pick(by.user, card) && fits(self, card));
        hand.map(|(place, _)| Spot { side: by.user, zone: Zone::Hand(place) }).collect()
    }

    /// The cards of a deck a player can look for.
    pub fn in_deck(&self, side: Side) -> impl Iterator<Item = Card> + '_ {
        self[side].deck.iter().copied().filter(move |&card| self.can_pick(side, card))
    }

    pub(crate) fn can_pick(&self, side: Side, card: Card) -> bool {
        !self[side].planted.contains(&card)
    }

    /// Whose card does what it does right now.
    pub(crate) fn who_acts(&self) -> Option<Side> {
        self.duty_of.or(self.working_link().map(|link| link.by.user))
    }

    /// Whether it's the opponent's card that does what happens to this player now.
    pub(crate) fn is_done_to(&self, side: Side) -> bool {
        self.who_acts().is_some_and(|user| user != side)
    }

    /// Whether cards go out of the duel instead of to a graveyard now.
    pub fn are_graveyards_closed(&self) -> bool {
        self.working_with(|rules| rules.empties_graveyards.then_some(())).next().is_some()
    }

    pub fn is_in_graveyard(&self, card: Card) -> bool {
        self[card.owner].graveyard.contains(&card)
    }

    /// Puts a card this player had into the graveyard. Whether it got there because of the opponent.
    fn lose(&mut self, side: Side, card: Card) -> bool {
        let is_lost = self.bury(card) && self.is_done_to(side);
        if is_lost {
            self[card.owner].lost.push(card);
        }
        is_lost
    }

    /// Puts a card that's nowhere now into its owner's graveyard. Whether it got there.
    pub(crate) fn bury(&mut self, card: Card) -> bool {
        if self.rules(card).is_token {
            return false;
        }
        if self.are_graveyards_closed() {
            self.remove(card);
            return false;
        }
        self[card.owner].fallen.retain(|&other| other != card);
        self.materials.retain(|&other| other != card);
        self[card.owner].graveyard.push(card);
        self.note(Event::Buried { card });
        self.trigger(On::Buried, card, card.owner, None);
        true
    }

    /// Takes a card out of the duel, from wherever it is but the table.
    pub fn remove(&mut self, card: Card) {
        self.leave_pile(card);
        self[card.owner].removed.push(card);
        self.note(Event::Removed { card });
    }

    /// Destroys a card in a hand or a deck. It doesn't count as discarded.
    pub fn throw_away(&mut self, card: Card) {
        if self.leave_pile(card) {
            self.lose(card.owner, card);
            self.happened(Moment::ThrownAway);
        }
    }

    /// Takes the topmost of the same cards, whichever was picked.
    pub fn deck_to_hand(&mut self, side: Side, card: Card) {
        let place = self[side].deck.iter().position(|other| other.id == card.id);
        if let Some(card) = place.and_then(|place| self[side].deck.remove(place)) {
            self.add_to_hand(side, card);
        }
    }

    /// Puts these cards of a deck on top of it, the first one topmost.
    pub fn put_on_deck(&mut self, side: Side, cards: &[Card]) {
        for &card in cards.iter().rev() {
            if self.leave_pile(card) {
                self[side].deck.push_front(card);
            }
        }
    }

    /// This player has it to themselves until the turn ends.
    pub fn steal_from_graveyard(&mut self, side: Side, card: Card) {
        if self[card.owner].graveyard.contains(&card) && self.leave_pile(card) {
            self[side].hand.push(card);
            self.events.push(Event::ToHand { side, card });
            self.mark_player(side, PlayerMark::Stole(card), 0);
        }
    }

    pub fn graveyard_to_hand(&mut self, card: Card) {
        if self.is_in_graveyard(card) && self.leave_pile(card) {
            self.add_to_hand(card.owner, card);
        }
    }

    pub fn graveyard_to_deck_top(&mut self, card: Card) {
        if self.is_in_graveyard(card) && self.leave_pile(card) {
            self.add_to_deck_top(card);
        }
    }

    pub fn graveyard_to_deck_bottom(&mut self, card: Card) {
        if self[card.owner].graveyard.contains(&card) && self.leave_pile(card) && !self.goes_back(card) {
            self[card.owner].deck.push_back(card);
        }
    }

    /// This player gets a card back that's out of the duel.
    pub fn removed_to_hand(&mut self, side: Side, card: Card) {
        if self[card.owner].removed.contains(&card) && self.leave_pile(card) {
            self[side].hand.push(card);
            self.events.push(Event::ToHand { side, card });
        }
    }

    pub fn removed_to_graveyard(&mut self, card: Card) {
        if self[card.owner].removed.contains(&card) && self.leave_pile(card) {
            let was_material = self.was_material(card);
            if self.bury(card) && was_material {
                self.materials.push(card);
            }
        }
    }

    pub fn deck_to_top(&mut self, side: Side, card: Card) {
        if self.leave_pile(card) {
            self[side].deck.push_front(card);
        }
    }

    pub fn graveyard_into_deck(&mut self, side: Side) {
        for card in std::mem::take(&mut self[side].graveyard) {
            if !self.goes_back(card) {
                self[side].deck.push_back(card);
            }
        }
        self.shuffle_deck(side);
    }

    pub(crate) fn add_to_deck_top(&mut self, card: Card) {
        if !self.goes_back(card) {
            self[card.owner].deck.push_front(card);
        }
    }

    pub fn hand_to_deck_top(&mut self, side: Side, hand: usize) {
        if hand < self[side].hand.len() {
            let card = self[side].hand.remove(hand);
            self.add_to_deck_top(card);
        }
    }

    pub fn hand_to_deck_bottom(&mut self, side: Side, hand: usize) {
        if hand < self[side].hand.len() {
            let card = self[side].hand.remove(hand);
            if !self.goes_back(card) {
                self[card.owner].deck.push_back(card);
            }
        }
    }

    /// Two players give each other a card of the hand.
    pub fn swap_in_hands(&mut self, hands: [usize; 2]) {
        let places = [Side::A, Side::B].map(|side| hands[side as usize] < self[side].hand.len());
        if places == [true, true] {
            let [a, b] = [Side::A, Side::B].map(|side| self[side].hand.remove(hands[side as usize]));
            self[Side::A].hand.push(b);
            self[Side::B].hand.push(a);
        }
    }

    /// The other player saw it, so the hand is shuffled.
    pub(crate) fn add_to_hand(&mut self, side: Side, card: Card) {
        if self.goes_back(card) {
            return;
        }
        self[side].hand.push(card);
        self[side].shuffle_hand = true;
        self.events.push(Event::ToHand { side, card });
    }

    /// Takes a card out of whichever pile or hand it's in.
    pub(crate) fn leave_pile(&mut self, card: Card) -> bool {
        self.forget_spared(card);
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

    pub fn shuffle_hands(&mut self) {
        self.players.iter_mut().for_each(|player| player.shuffle_hand = true);
    }

    pub fn shuffle_deck(&mut self, side: Side) {
        let player = &mut self.players[side];
        self.random.shuffle_cards(player.deck.make_contiguous());
        self.events.push(Event::ShuffledDeck { side });
    }
}
