use crate::card::{Card, CardTable};
use crate::chain::{ChainStep, Link, Window};
use crate::effect::{How, Moment, Use};
use crate::question::Question;
use crate::random::Random;
use crate::table::Spot;
use crate::turn::Step;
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
    Draw,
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

#[derive(Clone, Debug, PartialEq, Eq)]
pub struct Monster {
    pub card: Card,
    pub position: Position,
    /// both only until the turn ends
    pub position_locked: bool,
    pub has_attacked: bool,
    /// the places of its equip cards, the oldest first
    pub equips: Vec<Spot>,
}

/// A spell or trap on the table.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct SpellCard {
    pub card: Card,
    pub face_up: bool,
    /// it can be used: quick-play spells and traps only from the turn after they were set
    pub ready: bool,
    /// it's on the chain
    pub in_use: bool,
}

impl SpellCard {
    pub fn works(&self) -> bool {
        self.face_up && !self.in_use
    }
}

#[derive(Clone, Debug, Default)]
pub struct Player {
    pub life: u16,
    pub hand: Vec<Card>,
    /// the front is the top
    pub deck: VecDeque<Card>,
    /// the last one is the top
    pub graveyard: Vec<Card>,
    /// out of the duel
    pub removed: Vec<Card>,
    pub fusions: Vec<Card>,
    pub monsters: [Option<Monster>; ZONES],
    pub spells: [Option<SpellCard>; ZONES],
    pub field: Option<SpellCard>,
    pub has_summoned: bool,
    pub(crate) shuffle_hand: bool,
    /// they had to draw and couldn't
    pub(crate) out_of_cards: bool,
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

#[derive(Clone, Debug, Default)]
pub struct Deck {
    pub main: Vec<Card>,
    pub fusions: Vec<Card>,
}

impl From<Vec<Card>> for Deck {
    fn from(main: Vec<Card>) -> Self {
        Deck { main, fusions: Vec::new() }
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
    TurnBegan {
        side: Side,
        turn: u16,
    },
    PhaseBegan(Phase),
    Drew {
        side: Side,
        card: Card,
    },
    Tributed {
        spot: Spot,
        card: Card,
    },
    Summoned {
        spot: Spot,
        card: Card,
        how: How,
    },
    /// a monster or a spell or trap, face down
    Set {
        spot: Spot,
        card: Card,
    },
    TurnedUp {
        spot: Spot,
        card: Card,
        position: Position,
    },
    ChangedPosition {
        spot: Spot,
        position: Position,
    },
    Attacked {
        attacker: Spot,
        target: Option<Spot>,
    },
    Used {
        side: Side,
        card: Card,
    },
    Negated {
        card: Card,
    },
    Equipped {
        equip: Spot,
        monster: Spot,
    },
    UsedUp {
        spot: Spot,
        card: Card,
    },
    ToHand {
        side: Side,
        card: Card,
    },
    ShuffledDeck {
        side: Side,
    },
    LostLife {
        side: Side,
        amount: u16,
    },
    Destroyed {
        spot: Spot,
        card: Card,
    },
    Discarded {
        side: Side,
        card: Card,
    },
    Ended(Outcome),
}

#[derive(Clone)]
pub struct Duel {
    pub(crate) cards: CardTable,
    pub(crate) players: [Player; 2],
    pub(crate) active: Side,
    pub(crate) turn: u16,
    pub(crate) phase: Phase,
    pub(crate) outcome: Option<Outcome>,
    pub(crate) events: Vec<Event>,
    pub(crate) random: Random,
    pub(crate) question: Option<Question>,
    pub(crate) step: Option<Step>,
    /// what just happened, and who is still to be asked about it
    pub(crate) moments: Vec<Moment>,
    pub(crate) window: Option<Window>,
    pub(crate) is_together: u8,
    /// effects that begin the next chain
    pub(crate) waiting: Vec<Use>,
    pub(crate) chain: Vec<Link>,
    pub(crate) chain_step: Option<ChainStep>,
    pub(crate) picking_for: usize,
    /// cards of the chain that leave the table when it's over
    pub(crate) used_up: Vec<(Spot, Card)>,
    /// from the hit to the end of a fight only counter traps and cards that fit the moment can be used
    pub(crate) in_fight: bool,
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
    pub fn new(cards: CardTable, decks: [Deck; 2], first: Side, random: Random) -> Self {
        let players = decks.map(|deck| Player { life: START_LIFE, deck: deck.main.into(), fusions: deck.fusions, ..Player::default() });
        let mut duel = Duel {
            cards,
            players,
            active: first,
            turn: 0,
            phase: Phase::Draw,
            outcome: None,
            events: Vec::new(),
            random,
            question: None,
            step: None,
            moments: Vec::new(),
            window: None,
            is_together: 0,
            waiting: Vec::new(),
            chain: Vec::new(),
            chain_step: None,
            picking_for: 0,
            used_up: Vec::new(),
            in_fight: false,
        };
        for side in [first, first.other()] {
            for _ in 0..START_HAND {
                duel.draw(side);
            }
        }
        duel.begin_turn();
        duel.run();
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

    /// What somebody has to decide, or nothing when the turn player can do what they want.
    pub fn question(&self) -> Option<&Question> {
        self.question.as_ref()
    }

    /// Who plays the next move.
    pub fn asked(&self) -> Side {
        self.question.as_ref().map_or(self.active, |question| question.side)
    }

    /// The next shuffle gives this order, by serial. For duels that were played elsewhere.
    pub fn expect_shuffle(&mut self, serials: Vec<u8>) {
        self.random.expect_shuffle(serials);
    }

    /// The next coin, die or random pick out of `limit` gives this.
    pub fn expect_roll(&mut self, limit: usize, value: usize) {
        self.random.expect_roll(limit, value);
    }

    /// How many of the expected shuffles and rolls didn't happen yet.
    pub fn still_expected(&self) -> usize {
        self.random.still_expected()
    }

    /// Everything that happened since the last call.
    pub fn take_events(&mut self) -> Vec<Event> {
        std::mem::take(&mut self.events)
    }

    pub(crate) fn draw(&mut self, side: Side) {
        match self[side].deck.pop_front() {
            Some(card) => {
                self[side].hand.push(card);
                self.events.push(Event::Drew { side, card });
            }
            None => self[side].out_of_cards = true,
        }
    }

    pub(crate) fn lose_life(&mut self, side: Side, amount: u16) {
        self[side].life = self[side].life.saturating_sub(amount);
        self.events.push(Event::LostLife { side, amount });
    }
}
