use crate::arriving::Arrival;
use crate::battle::Fight;
use crate::card::{Card, CardId, CardTable};
use crate::chain::{ChainStep, Link, Window};
use crate::duties::{Later, PutOff};
use crate::effect::{How, Moment, Use};
use crate::leaving::Away;
use crate::marks::PlayerMark;
use crate::moves::Move;
use crate::players::Players;
use crate::question::Question;
use crate::random::Random;
use crate::rules::Group;
use crate::table::{Spot, State};
use crate::ties::Tie;
use crate::turn::{Skip, Step};
use std::collections::VecDeque;
use std::ops::{Index, IndexMut};
use std::sync::OnceLock;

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
    Standby,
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
    /// face down, but still in attack position
    SetInAttack,
}

impl Position {
    pub fn is_face_up(self) -> bool {
        matches!(self, Position::Attack | Position::Defense)
    }

    pub fn is_attack(self) -> bool {
        matches!(self, Position::Attack | Position::SetInAttack)
    }

    pub fn face_up(self) -> Position {
        if self.is_attack() {
            Position::Attack
        } else {
            Position::Defense
        }
    }
}

#[derive(Clone, Debug, PartialEq, Eq)]
pub struct Monster {
    pub card: Card,
    pub position: Position,
    /// who it fights for when no card gives it to somebody else
    pub home: Side,
    /// also face down
    pub was_special_summoned: bool,
    /// it came out of a graveyard
    pub was_revived: bool,
    /// normal summoned, set or flip summoned this turn
    pub was_summoned_now: bool,
    /// these only until the turn ends
    pub position_locked: bool,
    pub has_attacked: bool,
    /// how often it can attack in this battle phase after the next time
    pub more_attacks: u8,
    /// after so many turns of whoever has it it's destroyed
    pub turns_left: Option<u8>,
    /// the oldest first
    pub ties: Vec<Tie>,
    pub state: State,
}

impl Monster {
    /// Lies there without having been summoned.
    pub(crate) fn new(card: Card, home: Side, position: Position, state: State) -> Self {
        Monster {
            card,
            position,
            home,
            was_special_summoned: false,
            was_revived: false,
            was_summoned_now: false,
            position_locked: false,
            has_attacked: false,
            more_attacks: 0,
            turns_left: None,
            ties: Vec::new(),
            state,
        }
    }
}

/// A spell or trap on the table.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct SpellCard {
    pub card: Card,
    pub face_up: bool,
    /// it can be used: quick-play spells and traps only from the turn after they were set
    pub ready: bool,
    pub state: State,
}

#[derive(Clone, Debug, Default)]
pub struct Player {
    pub life: u16,
    pub hand: Vec<Card>,
    /// the front is the top
    pub deck: VecDeque<Card>,
    /// the last one is the top
    pub graveyard: Vec<Card>,
    /// those of them that were beaten in battle this turn
    pub fallen: Vec<Card>,
    /// those that the opponent's cards sent there from the hand or the deck this turn
    pub lost: Vec<Card>,
    /// out of the duel
    pub removed: Vec<Card>,
    pub fusions: Vec<Card>,
    /// cards the opponent hid in this deck. Nobody can pick or discard them, they do something when they're drawn
    pub planted: Vec<Card>,
    pub monsters: [Option<Monster>; ZONES],
    pub spells: [Option<SpellCard>; ZONES],
    pub field: Option<SpellCard>,
    pub has_summoned: bool,
    /// they did something in the first main phase
    pub has_acted: bool,
    /// a monster came out face up or was special summoned this turn
    pub got_monster: bool,
    /// one of their own monsters went from their side of the table to the graveyard this turn
    pub lost_monster: bool,
    pub(crate) shuffle_hand: bool,
    /// with how many more turns they last
    pub marks: Vec<(PlayerMark, u8)>,
    pub skips: Vec<Skip>,
    /// they had to draw and couldn't
    pub(crate) out_of_cards: bool,
    /// tokens get the numbers after it
    pub(crate) last_serial: u8,
}

impl Player {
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
    /// everybody sees a card that lies face down, then it's turned back
    Shown {
        spot: Spot,
        card: Card,
    },
    TurnedDown {
        spot: Spot,
        card: Card,
    },
    ChangedPosition {
        spot: Spot,
        position: Position,
    },
    ChangedSides {
        from: Spot,
        to: Spot,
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
    /// a player named a card
    Named {
        side: Side,
        id: CardId,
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
    GainedLife {
        side: Side,
        amount: u16,
    },
    /// a coin or a die: a number below the limit
    Rolled {
        limit: usize,
        value: usize,
    },
    /// to the graveyard, without being destroyed
    SentAway {
        spot: Spot,
        card: Card,
    },
    Destroyed {
        spot: Spot,
        card: Card,
    },
    Discarded {
        side: Side,
        card: Card,
    },
    /// it's in its owner's graveyard now, after one of the above or from the deck
    Buried {
        card: Card,
    },
    /// it's out of the duel now
    Removed {
        card: Card,
    },
    Ended(Outcome),
}

#[derive(Clone)]
pub struct Duel {
    pub(crate) cards: CardTable,
    pub(crate) players: Players,
    pub(crate) active: Side,
    pub(crate) turn: u16,
    pub(crate) phase: Phase,
    pub(crate) is_turn_skipped: bool,
    /// spells and traps can't be used or set until this player's draw phase from this turn on
    pub(crate) locked_until: Option<(Side, u16)>,
    /// monsters that come back to the same place later
    pub(crate) away: Vec<Away>,
    pub(crate) outcome: Option<Outcome>,
    pub(crate) events: Vec<Event>,
    pub(crate) random: Random,
    pub(crate) question: Option<Question>,
    pub(crate) step: Option<Step>,
    /// what just happened, and who is still to be asked about it
    pub(crate) moments: Vec<Moment>,
    pub(crate) window: Option<Window>,
    pub(crate) is_together: u8,
    /// how everything was before the cards that leave the table right now did
    pub(crate) before_leaving: Option<Box<Duel>>,
    /// effects that begin the next chain
    pub(crate) waiting: Vec<Use>,
    /// worked out when somebody asks for them
    pub(crate) legal_moves: OnceLock<Vec<Move>>,
    pub(crate) chain: Vec<Link>,
    pub(crate) chain_step: Option<ChainStep>,
    pub(crate) picking_for: usize,
    /// cards that couldn't join this chain and are still to be made up for
    pub(crate) stuck: usize,
    /// cards of the chain that leave the table when it's over
    pub(crate) used_up: Vec<(Spot, Card)>,
    pub(crate) fight: Option<Fight>,
    /// a monster that isn't summoned yet because a card was used on it
    pub(crate) arriving: Option<Arrival>,
    /// effects that start at the end of this turn
    pub(crate) later: Vec<Later>,
    pub(crate) put_off: Vec<PutOff>,
    /// cards that don't work until the turn ends
    pub(crate) negated_today: Vec<Group>,
    pub(crate) last_number: u32,
    /// until the turn ends, what would add to a monster takes away and the other way round
    pub(crate) is_reversed: bool,
    /// monsters that are only special summoned and were out properly
    pub(crate) revivable: Vec<Card>,
    /// cards in graveyards that got there as fusion material
    pub(crate) materials: Vec<Card>,
    /// whose card does what it does in this phase right now
    pub(crate) duty_of: Option<Side>,
    /// the first monster that attacked in this battle phase
    pub(crate) first_attacker: Option<Card>,
    /// monsters their owners lost to the other player this turn, in battle or to a card
    pub(crate) lost_monsters: Vec<Card>,
    /// cards that the one in a place leaves alone because they were there before it
    pub(crate) spared: Vec<(Spot, Card)>,
}

impl Index<Side> for Duel {
    type Output = Player;
    fn index(&self, side: Side) -> &Player {
        &self.players[side]
    }
}

impl IndexMut<Side> for Duel {
    fn index_mut(&mut self, side: Side) -> &mut Player {
        self.legal_moves.take();
        &mut self.players[side]
    }
}

impl Duel {
    /// Begins a duel with decks that are already shuffled, the first card is the top one.
    pub fn new(cards: CardTable, decks: [Deck; 2], first: Side, random: Random) -> Self {
        let players = decks.map(|deck| {
            let last_serial = deck.main.iter().chain(&deck.fusions).map(|card| card.serial).max().unwrap_or(0);
            Player { life: START_LIFE, deck: deck.main.into(), fusions: deck.fusions, last_serial, ..Player::default() }
        });
        let mut duel = Duel {
            cards,
            players: Players::new(players),
            active: first,
            turn: 0,
            phase: Phase::Draw,
            is_turn_skipped: false,
            locked_until: None,
            away: Vec::new(),
            outcome: None,
            events: Vec::new(),
            random,
            question: None,
            step: None,
            moments: Vec::new(),
            window: None,
            is_together: 0,
            before_leaving: None,
            waiting: Vec::new(),
            legal_moves: OnceLock::new(),
            chain: Vec::new(),
            chain_step: None,
            picking_for: 0,
            stuck: 0,
            used_up: Vec::new(),
            fight: None,
            arriving: None,
            later: Vec::new(),
            put_off: Vec::new(),
            negated_today: Vec::new(),
            last_number: 0,
            is_reversed: false,
            revivable: Vec::new(),
            materials: Vec::new(),
            duty_of: None,
            first_attacker: None,
            lost_monsters: Vec::new(),
            spared: Vec::new(),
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

    /// The monsters their owners lost to the other player this turn, the first one first.
    pub fn lost_monsters(&self) -> &[Card] {
        &self.lost_monsters
    }

    /// For duels that were played elsewhere: the order of the cards after each of the next shuffles, by serial,
    /// what the next coins, dice and random picks give, each after its limit, and in which order the monsters lie then.
    pub fn expect(&mut self, shuffles: Vec<Vec<u8>>, rolls: Vec<(usize, usize)>, monsters: Vec<u8>) {
        self.random.expect(shuffles, rolls, monsters);
    }

    /// How many of the expected shuffles didn't happen yet.
    pub fn shuffles_expected(&self) -> usize {
        self.random.shuffles_expected()
    }

    /// Everything that happened since the last call.
    pub fn take_events(&mut self) -> Vec<Event> {
        std::mem::take(&mut self.events)
    }

    pub(crate) fn lose_life(&mut self, side: Side, amount: u16) {
        self[side].life = self[side].life.saturating_sub(amount);
        self.events.push(Event::LostLife { side, amount });
    }
}
