//! The rules of a duel, without a window or graphics.
//!
//! ```text
//! let mut duel = Duel::new(cards, decks, Side::A, Random::new(1));
//! let moves = duel.legal_moves();
//! duel.play(moves[0])?;
//! for event in duel.take_events() { .. }
//! ```

mod actions;
mod arriving;
mod battle;
mod card;
mod cards;
mod chain;
mod duel;
mod effect;
mod fighting;
mod moves;
mod piles;
mod question;
mod random;
mod table;
mod ties;
mod turn;
mod worth;

pub use battle::Fight;
pub use card::{Attribute, Card, CardId, CardInfo, CardTable, Frame, Kind, Race, Spell, Stats, Trap};
pub use chain::Link;
pub use duel::{Deck, Duel, Event, Monster, Outcome, Phase, Player, Position, Side, SpellCard, HAND_LIMIT, START_HAND, START_LIFE, ZONES};
pub use effect::{Act, How, Moment, OwnSummon, Rules, SpecialOnly, Target, Use};
pub use fighting::{Fighter, Fighting};
pub use moves::{IllegalMove, Move, Tributes};
pub use question::{Ask, Choice, Question};
pub use random::Random;
pub use table::{Leaving, Spot, State, Zone};
pub use ties::{Mark, PlayerMark, Tie};
pub use turn::Skip;
pub use worth::Change;
