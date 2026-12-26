use crate::card::{Attribute, Card, CardId, Race};
use crate::duel::{Duel, Event, Position, Side};
use crate::effect::{Cost, Use};
use crate::moves::Move;
use crate::table::{Spot, Zone};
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
    /// one of these summons, or setting a monster
    Summon(Vec<Move>),
    /// pick one of these cards
    Card(Vec<Card>),
    /// pick one more of these cards
    Cards {
        cards: Vec<Card>,
        picked: Vec<Card>,
        /// or have enough
        can_stop: bool,
    },
    /// attack position or this one for a monster about to be summoned
    Position(Card, Position),
    /// something this card offers or wants to be paid for
    YesOrNo(Card),
    /// the player this card is for
    Player(Card),
    /// one of so many things this card can do
    Option(Card, usize),
    /// another battle phase after this one, or on to the second main phase, or back to this one
    NextBattle,
    /// heads or tails
    Coin,
    Race,
    Attribute(Vec<Attribute>),
    /// name any card there is
    AnyCard,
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
    Back,
    Heads,
    Tails,
    Race(Race),
    Attribute(Attribute),
    Named(CardId),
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
    AttackTarget,
    HandLimit,
    Summon,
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

    /// Lets a player pick so many of these cards, one after another. With `can_stop` it can be less, but at least one.
    pub fn ask_cards(
        &mut self,
        side: Side,
        by: &Use,
        cards: Vec<Card>,
        count: usize,
        can_stop: bool,
        then: impl Fn(&mut Duel, &Use, Vec<Card>) + Clone + Send + Sync + 'static,
    ) {
        if !cards.is_empty() {
            self.ask_more_cards(side, by, cards, Vec::new(), count, can_stop, then);
        }
    }

    #[allow(clippy::too_many_arguments)]
    fn ask_more_cards(
        &mut self,
        side: Side,
        by: &Use,
        cards: Vec<Card>,
        picked: Vec<Card>,
        count: usize,
        can_stop: bool,
        then: impl Fn(&mut Duel, &Use, Vec<Card>) + Clone + Send + Sync + 'static,
    ) {
        if picked.len() == count.min(cards.len()) {
            return then(self, by, picked);
        }
        let ask = Ask::Cards { cards: cards.clone(), picked: picked.clone(), can_stop: can_stop && !picked.is_empty() };
        self.ask_for(side, by, ask, move |duel, by, choice| {
            let mut picked = picked.clone();
            match choice {
                Choice::Card(card) => {
                    picked.push(card);
                    duel.ask_more_cards(side, by, cards.clone(), picked, count, can_stop, then.clone());
                }
                _ => then(duel, by, picked),
            }
        });
    }

    /// Makes a player discard so many cards of their choice, or all there are.
    pub fn ask_discard(&mut self, side: Side, by: &Use, count: usize, then: impl Fn(&mut Duel, &Use) + Clone + Send + Sync + 'static) {
        if count == 0 || self[side].hand.iter().all(|&card| !self.can_pick(side, card)) {
            return then(self, by);
        }
        self.ask_for(side, by, Ask::Discard, move |duel, by, choice| {
            if let Choice::Spot(Spot { zone: Zone::Hand(hand), .. }) = choice {
                duel.discard(side, hand);
                duel.ask_discard(side, by, count - 1, then.clone());
            }
        });
    }

    /// Lets a player summon or set a monster from the hand, even if they did that already this turn.
    pub fn ask_to_summon_one(&mut self, side: Side) {
        let summons = self.normal_summons(side);
        if !summons.is_empty() {
            self.ask(side, Ask::Summon(summons), Then::Summon);
        }
    }

    /// Lets a player pick a card of a hand. If it isn't their own it's shuffled then.
    pub fn ask_hand(&mut self, side: Side, by: &Use, whose: Side, then: impl Fn(&mut Duel, &Use, usize) + Send + Sync + 'static) {
        self[whose].shuffle_hand |= side != whose;
        let cards = (0..self[whose].hand.len()).map(|hand| Spot { side: whose, zone: Zone::Hand(hand) }).collect();
        self.ask_spot(side, by, cards, move |duel, by, spot| {
            if let Zone::Hand(hand) = spot.zone {
                then(duel, by, hand);
            }
        });
    }

    /// Lets a player pick one of these places.
    pub fn ask_spot(&mut self, side: Side, by: &Use, spots: Vec<Spot>, then: impl Fn(&mut Duel, &Use, Spot) + Send + Sync + 'static) {
        if spots.is_empty() {
            return;
        }
        self.ask_for(side, by, Ask::Target(spots.into_iter().map(Choice::Spot).collect()), move |duel, by, choice| {
            if let Choice::Spot(spot) = choice {
                then(duel, by, spot);
            }
        });
    }

    /// The same, but the player can also have enough.
    pub fn ask_spot_or_stop(
        &mut self,
        side: Side,
        by: &Use,
        spots: Vec<Spot>,
        can_stop: bool,
        then: impl Fn(&mut Duel, &Use, Spot) + Send + Sync + 'static,
    ) {
        self.ask_spot(side, by, spots, then);
        if let Some(Question { ask: Ask::Target(choices), .. }) = &mut self.question {
            choices.extend(can_stop.then_some(Choice::No));
        }
    }

    pub fn ask_yes_or_no(&mut self, side: Side, by: &Use, then: impl Fn(&mut Duel, &Use, bool) + Send + Sync + 'static) {
        self.ask_for(side, by, Ask::YesOrNo(by.card), move |duel, by, choice| then(duel, by, choice == Choice::Yes));
    }

    pub fn ask_position(
        &mut self,
        side: Side,
        by: &Use,
        card: Card,
        other: Position,
        then: impl Fn(&mut Duel, &Use, Position) + Send + Sync + 'static,
    ) {
        self.ask_for(side, by, Ask::Position(card, other), move |duel, by, choice| {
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

    pub fn ask_option(&mut self, side: Side, by: &Use, count: usize, then: impl Fn(&mut Duel, &Use, usize) + Send + Sync + 'static) {
        self.ask_for(side, by, Ask::Option(by.card, count), move |duel, by, choice| {
            if let Choice::Option(option) = choice {
                then(duel, by, option);
            }
        });
    }

    pub fn ask_race(&mut self, side: Side, by: &Use, then: impl Fn(&mut Duel, &Use, Race) + Send + Sync + 'static) {
        self.ask_for(side, by, Ask::Race, move |duel, by, choice| {
            if let Choice::Race(race) = choice {
                then(duel, by, race);
            }
        });
    }

    pub fn ask_any_card(&mut self, side: Side, by: &Use, then: impl Fn(&mut Duel, &Use, CardId) + Send + Sync + 'static) {
        self.ask_for(side, by, Ask::AnyCard, move |duel, by, choice| {
            if let Choice::Named(id) = choice {
                duel.events.push(Event::Named { side, id });
                then(duel, by, id);
            }
        });
    }

    pub fn ask_attribute(
        &mut self,
        side: Side,
        by: &Use,
        choices: Vec<Attribute>,
        then: impl Fn(&mut Duel, &Use, Attribute) + Send + Sync + 'static,
    ) {
        self.ask_for(side, by, Ask::Attribute(choices), move |duel, by, choice| {
            if let Choice::Attribute(attribute) = choice {
                then(duel, by, attribute);
            }
        });
    }
}
