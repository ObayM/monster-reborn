use crate::card::{Card, CardId, CardTable, Stats};
use std::collections::VecDeque;
use std::ops::{Index, IndexMut};

pub const START_LIFE: u16 = 8000;
pub const START_HAND: usize = 5;
pub const HAND_LIMIT: usize = 6;
pub const ZONES: usize = 5;

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Side {
    A,
    B,
}

impl Side {
    pub fn other(self) -> Side {
        match self {
            Side::A => Side::B,
            Side::B => Side::A,
        }
    }
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Phase {
    Main1,
    Battle,
    Main2,
    End,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Position {
    Attack,
    Defense,
    /// face down, in defense position
    Set,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct Monster {
    pub card: Card,
    pub position: Position,
    /// both only until the turn ends
    pub position_locked: bool,
    pub has_attacked: bool,
}

#[derive(Clone, Debug, Default)]
pub struct Player {
    pub life: u16,
    pub hand: Vec<Card>,
    /// the front is the top
    pub deck: VecDeque<Card>,
    /// the last one is the top
    pub graveyard: Vec<Card>,
    pub monsters: [Option<Monster>; ZONES],
    pub has_summoned: bool,
}

impl Player {
    pub fn free_zone(&self) -> Option<usize> {
        self.monsters.iter().position(Option::is_none)
    }

    /// The zones with a monster in them.
    pub fn occupied(&self) -> impl Iterator<Item = (usize, &Monster)> {
        self.monsters.iter().enumerate().filter_map(|(zone, monster)| Some((zone, monster.as_ref()?)))
    }

    pub fn has_monsters(&self) -> bool {
        self.occupied().next().is_some()
    }
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Outcome {
    Won(Side),
    Draw,
}

/// Something that happened, in order. Whatever shows the duel plays these.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Event {
    TurnBegan { side: Side, turn: u16 },
    PhaseBegan(Phase),
    Drew { side: Side, card: Card },
    Tributed { side: Side, zone: usize, card: Card },
    Summoned { side: Side, zone: usize, card: Card },
    Set { side: Side, zone: usize, card: Card },
    TurnedUp { side: Side, zone: usize, card: Card, position: Position },
    ChangedPosition { side: Side, zone: usize, position: Position },
    Attacked { side: Side, zone: usize, target: Option<usize> },
    LostLife { side: Side, amount: u16 },
    Destroyed { side: Side, zone: usize, card: Card },
    Discarded { side: Side, card: Card },
    Ended(Outcome),
}

#[derive(Clone, Debug)]
pub struct Duel {
    pub(crate) cards: CardTable,
    pub(crate) players: [Player; 2],
    pub(crate) active: Side,
    pub(crate) turn: u16,
    pub(crate) phase: Phase,
    pub(crate) outcome: Option<Outcome>,
    pub(crate) events: Vec<Event>,
}

impl Index<Side> for Duel {
    type Output = Player;
    fn index(&self, side: Side) -> &Player {
        &self.players[side as usize]
    }
}

impl IndexMut<Side> for Duel {
    fn index_mut(&mut self, side: Side) -> &mut Player {
        &mut self.players[side as usize]
    }
}

impl Duel {
    /// Begins a duel with decks that are already shuffled, the first card is the top one.
    pub fn new(cards: CardTable, decks: [Vec<Card>; 2], first: Side) -> Self {
        let players = decks.map(|deck| Player { life: START_LIFE, deck: deck.into(), ..Player::default() });
        let mut duel = Duel { cards, players, active: first, turn: 0, phase: Phase::Main1, outcome: None, events: Vec::new() };
        for side in [first, first.other()] {
            for _ in 0..START_HAND {
                duel.draw(side);
            }
        }
        duel.begin_turn();
        duel
    }

    /// Whose turn it is.
    pub fn active(&self) -> Side {
        self.active
    }

    /// Counts from 0, for both players together.
    pub fn turn(&self) -> u16 {
        self.turn
    }

    pub fn phase(&self) -> Phase {
        self.phase
    }

    pub fn outcome(&self) -> Option<Outcome> {
        self.outcome
    }

    pub fn stats(&self, id: CardId) -> Stats {
        self.cards.stats(id)
    }

    /// Everything that happened since the last call.
    pub fn take_events(&mut self) -> Vec<Event> {
        std::mem::take(&mut self.events)
    }

    /// Whoever has to draw from an empty deck loses.
    pub(crate) fn draw(&mut self, side: Side) {
        match self[side].deck.pop_front() {
            Some(card) => {
                self[side].hand.push(card);
                self.events.push(Event::Drew { side, card });
            }
            None => self.end(Outcome::Won(side.other())),
        }
    }

    pub(crate) fn lose_life(&mut self, side: Side, amount: u16) {
        if amount == 0 {
            return;
        }
        self[side].life = self[side].life.saturating_sub(amount);
        self.events.push(Event::LostLife { side, amount });
        if self[side].life == 0 {
            self.end(Outcome::Won(side.other()));
        }
    }

    pub(crate) fn end(&mut self, outcome: Outcome) {
        if self.outcome.is_none() {
            self.outcome = Some(outcome);
            self.events.push(Event::Ended(outcome));
        }
    }

    /// Takes a monster off the table and puts it in the graveyard.
    pub(crate) fn send_to_graveyard(&mut self, side: Side, zone: usize) -> Option<Card> {
        let card = self[side].monsters[zone].take()?.card;
        self[side].graveyard.push(card);
        Some(card)
    }
}
