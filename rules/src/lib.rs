//! The rules of a duel, without a window or graphics.
//!
//! ```text
//! let mut duel = Duel::new(cards, decks, Side::A);
//! let moves = duel.legal_moves();
//! duel.play(moves[0])?;
//! for event in duel.take_events() { .. }
//! ```

mod battle;
mod card;
mod duel;
mod moves;
mod random;
mod turn;

pub use card::{Card, CardId, CardTable, Stats};
pub use duel::{Duel, Event, Monster, Outcome, Phase, Player, Position, Side, HAND_LIMIT, START_HAND, START_LIFE, ZONES};
pub use moves::{IllegalMove, Move, Tributes};
pub use random::Random;
