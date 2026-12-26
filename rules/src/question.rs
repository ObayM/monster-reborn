use crate::battle::Fight;
use crate::card::{Card, Race};
use crate::duel::{Duel, Position, Side};
use crate::effect::{Cost, Use};
use crate::table::Spot;
use std::sync::Arc;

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
    /// give up one of these monsters
    Tribute(Vec<Spot>),
    /// the monsters changed after the attack: pick what to attack, or pass
    AttackTarget(Vec<Spot>),
    /// discard a card of the hand
    Discard,
    /// pick one of these cards
    Card(Vec<Card>),
    /// attack or defense position for a monster about to be summoned
    Position(Card),
    /// something this card offers or wants to be paid for
    YesOrNo(Card),
    /// the player this card is for
    Player(Card),
    /// one of so many things this card can do
    Option(Card, usize),
    /// heads or tails
    Coin,
    Race,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Choice {
    Spot(Spot),
    Card(Card),
    Position(Position),
    Yes,
    No,
    Player(Side),
    Option(usize),
    Heads,
    Tails,
    Race(Race),
}

type Answered = Arc<dyn Fn(&mut Duel, Choice) + Send + Sync>;

/// What an answer is for.
#[derive(Clone)]
pub(crate) enum Then {
    /// a card is used on what just happened
    Window,
    /// a card is used on the newest link of the chain
    Chain,
    /// so many more to discard or give up
    Pay(usize),
    /// whether to pay this
    PayOffer(&'static Cost),
    Target {
        can_pass: bool,
    },
    Player,
    /// which of the things the card can do
    Option,
    /// whether to pick one more target
    MoreTargets,
    AttackTarget(Fight),
    HandLimit,
    Go(Answered),
}

/// Questions for cards. The answer comes later, so this has to be the last thing an effect does: what comes after it
/// goes in `then`.
impl Duel {
    pub(crate) fn ask(&mut self, side: Side, ask: Ask, then: Then) {
        self.question = Some(Question { side, ask, then });
    }

    pub(crate) fn ask_for(&mut self, side: Side, by: &Use, ask: Ask, then: impl Fn(&mut Duel, &Use, Choice) + Send + Sync + 'static) {
        let by = by.clone();
        self.ask(side, ask, Then::Go(Arc::new(move |duel, choice| then(duel, &by, choice))));
    }

    /// Without any cards nothing is asked and nothing happens.
    pub fn ask_card(&mut self, side: Side, by: &Use, cards: Vec<Card>, then: impl Fn(&mut Duel, &Use, Card) + Send + Sync + 'static) {
        if cards.is_empty() {
            return;
        }
        self.ask_for(side, by, Ask::Card(cards), move |duel, by, choice| {
            if let Choice::Card(card) = choice {
                then(duel, by, card);
            }
        });
    }

    pub fn ask_yes_or_no(&mut self, side: Side, by: &Use, then: impl Fn(&mut Duel, &Use, bool) + Send + Sync + 'static) {
        self.ask_for(side, by, Ask::YesOrNo(by.card), move |duel, by, choice| then(duel, by, choice == Choice::Yes));
    }

    pub fn ask_position(&mut self, side: Side, by: &Use, card: Card, then: impl Fn(&mut Duel, &Use, Position) + Send + Sync + 'static) {
        self.ask_for(side, by, Ask::Position(card), move |duel, by, choice| {
            if let Choice::Position(position) = choice {
                then(duel, by, position);
            }
        });
    }

    /// Lets a player call a coin and tosses it.
    pub fn toss_coin(&mut self, side: Side, by: &Use, then: impl Fn(&mut Duel, &Use, bool) + Send + Sync + 'static) {
        self.ask_for(side, by, Ask::Coin, move |duel, by, choice| {
            let is_heads = duel.roll(2) == 0;
            then(duel, by, is_heads == (choice == Choice::Heads));
        });
    }

    pub fn ask_race(&mut self, side: Side, by: &Use, then: impl Fn(&mut Duel, &Use, Race) + Send + Sync + 'static) {
        self.ask_for(side, by, Ask::Race, move |duel, by, choice| {
            if let Choice::Race(race) = choice {
                then(duel, by, race);
            }
        });
    }
}
