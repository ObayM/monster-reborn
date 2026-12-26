//! The rules of a duel, without a window or graphics.
//!
//! ```text
//! let mut duel = Duel::new(cards, decks, Side::A, Random::new(1));
//! let moves = duel.legal_moves();
//! duel.play(moves[0])?;
//! for event in duel.take_events() { .. }
//! ```

mod actions;
mod allowed;
mod arriving;
mod battle;
mod card;
mod cards;
mod chain;
mod costs;
mod duel;
mod duties;
mod effect;
mod fight_result;
mod fighting;
mod leaving;
mod marks;
mod moves;
mod piles;
mod players;
mod question;
mod random;
mod rules;
mod settling;
mod table;
mod targets;
mod ties;
mod turn;
mod using;
mod watching;
mod worth;

pub use battle::Fight;
pub use card::{Attribute, Card, CardId, CardInfo, CardTable, Frame, Kind, Race, Spell, Stats, Trap};
pub use chain::Link;
pub use duel::{Deck, Duel, Event, Monster, Outcome, Phase, Player, Position, Side, SpellCard, HAND_LIMIT, START_HAND, START_LIFE, ZONES};
pub use effect::{How, Moment, Target, Use};
pub use fighting::{Fighter, Fighting};
pub use leaving::Leaving;
pub use marks::{Mark, PlayerMark};
pub use moves::{IllegalMove, Move, Tributes};
pub use question::{Ask, Choice, Question};
pub use random::Random;
pub use rules::{Act, OwnSummon, Rules, SpecialOnly};
pub use table::{Spot, State, Zone};
pub use ties::Tie;
pub use turn::Skip;
pub use worth::Change;
