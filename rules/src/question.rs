use crate::battle::Fight;
use crate::card::Card;
use crate::duel::{Duel, Position, Side};
use crate::effect::Use;
use crate::table::Spot;

/// Something a player has to decide before the duel goes on. Without one it's the turn player's move.
#[derive(Clone)]
pub struct Question {
    pub side: Side,
    pub ask: Ask,
    pub(crate) then: Then,
}

#[derive(Clone, Debug, PartialEq, Eq)]
pub enum Ask {
    /// use one of the cards in these places, or pass
    Answer(Vec<Spot>),
    /// pick something for the card being used
    Target(Vec<Choice>),
    /// the monsters changed after the attack: pick what to attack, or pass
    AttackTarget(Vec<Spot>),
    /// discard a card of the hand
    Discard,
    /// pick one of these cards
    Card(Vec<Card>),
    /// attack or defense position for a monster about to be summoned
    Position(Card),
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Choice {
    Spot(Spot),
    Card(Card),
    Position(Position),
}

/// What an answer is for.
#[derive(Clone)]
pub(crate) enum Then {
    /// a card is used on what just happened
    Window,
    /// a card is used on the newest link of the chain
    Chain,
    /// so many more to discard
    Pay(usize),
    Target,
    Picked(fn(&mut Duel, &Use, Card)),
    Summon(Card),
    AttackTarget(Fight),
    HandLimit,
}

impl Duel {
    pub(crate) fn ask(&mut self, side: Side, ask: Ask, then: Then) {
        self.question = Some(Question { side, ask, then });
    }
}
