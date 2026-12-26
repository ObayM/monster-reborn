use crate::card::{Card, Kind, Stats};
use crate::chain::Link;
use crate::duel::{Duel, Event, Position, Side};
use crate::question::{Ask, Choice, Then};
use crate::table::{Leaving, Spot, Zone};

/// What a card does. Most cards need one or two of these, the rest is `..NOTHING`.
#[derive(Clone, Copy)]
pub struct Rules {
    /// using a spell or trap
    pub activate: Option<Effect>,
    /// when it's turned face up
    pub flip: Option<Effect>,
    /// when it goes from the table to the graveyard
    pub left_table: Option<Effect>,
    /// for equip cards
    pub equip: Option<Equip>,
    /// what the card at the first spot adds to the attack and defense of the monster at the second while it's out
    pub boost: Option<Boost>,
    /// keeps this monster from attacking while it's out
    pub stops_attack: Option<fn(&Duel, Spot) -> bool>,
    /// whether to ask about this card after a summon and the like. After an attack every card counts
    pub fits: fn(&Moment) -> bool,
}

pub const NOTHING: Rules =
    Rules { activate: None, flip: None, left_table: None, equip: None, boost: None, stops_attack: None, fits: |_| false };

pub type Boost = fn(&Duel, Spot, Spot) -> (i32, i32);

/// A spell or trap that only does something when it's used.
pub const fn used(effect: Effect) -> Rules {
    Rules { activate: Some(effect), ..NOTHING }
}

#[derive(Clone, Copy)]
pub struct Equip {
    pub fits: fn(&Duel, Spot) -> bool,
    pub boost: fn(&Duel, Spot) -> (i32, i32),
}

/// Something that goes on the chain.
#[derive(Clone, Copy)]
pub struct Effect {
    /// whether it makes sense now. The cost and having a target are checked anyway
    pub can_use: fn(&Duel, &Use) -> bool,
    pub cost: Cost,
    pub target: Targets,
    pub run: fn(&mut Duel, &Use),
}

/// To fill in the rest of an effect.
pub const EFFECT: Effect = Effect { can_use: |_, _| true, cost: Cost::Free, target: Targets::None, run: |_, _| {} };

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Cost {
    Free,
    Life(u16),
    Discard(usize),
}

/// What has to be picked when the card is used.
#[derive(Clone, Copy)]
pub enum Targets {
    None,
    OnTable(fn(&Duel, &Use, Spot) -> bool),
    InGraveyard(fn(&Duel, &Use, Card) -> bool),
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct Target {
    pub card: Card,
    /// None in a graveyard
    pub spot: Option<Spot>,
}

/// A card being used.
#[derive(Clone)]
pub struct Use {
    pub card: Card,
    pub user: Side,
    /// None when the card isn't on the table any more
    pub spot: Option<Spot>,
    pub effect: &'static Effect,
    /// what it's used on, if something just happened
    pub moment: Option<Moment>,
    /// the link of the chain it answers
    pub answers: Option<usize>,
    pub targets: Vec<Target>,
}

impl Use {
    pub(crate) fn new(card: Card, user: Side, spot: Option<Spot>, effect: &'static Effect) -> Self {
        Use { card, user, spot, effect, moment: None, answers: None, targets: Vec::new() }
    }
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum How {
    Normal,
    Flip,
    Special,
}

/// Something that happened and that cards can be used on.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Moment {
    DrawPhaseOver,
    EndPhase,
    BattleEnds,
    Summoned { spot: Spot, card: Card, how: How },
    Set(Spot),
    Attack { attacker: Spot, target: Option<Spot> },
    BattleDamage(Side),
    DestroyedInBattle(Card),
    LeftTable(Card),
    Discarded(Card),
}

/// What cards are written with.
impl Duel {
    pub fn kind(&self, card: Card) -> Kind {
        self.cards.info(card.id).kind
    }

    pub fn rules(&self, card: Card) -> &'static Rules {
        self.cards.info(card.id).rules
    }

    pub fn rules_at(&self, spot: Spot) -> Option<&'static Rules> {
        self.card_at(spot).map(|card| self.rules(card))
    }

    /// What's printed on a monster, nothing for other cards.
    pub fn printed(&self, card: Card) -> Stats {
        match self.kind(card) {
            Kind::Monster(stats) => stats,
            _ => Stats::default(),
        }
    }

    /// Where the first target lies, if it's still there.
    pub fn target(&self, by: &Use) -> Option<Spot> {
        let target = by.targets.first()?;
        target.spot.filter(|&spot| self.card_at(spot) == Some(target.card))
    }

    /// Whether the card that's being used still lies where it was.
    pub fn is_there(&self, by: &Use) -> bool {
        by.spot.is_some_and(|spot| self.card_at(spot) == Some(by.card))
    }

    /// The card this one answers.
    pub fn answered(&self, by: &Use) -> Option<&Link> {
        self.chain.get(by.answers?)
    }

    /// The card this one answers does nothing and is destroyed.
    pub fn negate_and_destroy(&mut self, by: &Use) {
        let Some(link) = by.answers.and_then(|i| self.chain.get_mut(i)) else { return };
        link.is_negated = true;
        let answered = link.by.clone();
        self.events.push(Event::Negated { card: answered.card });
        if self.is_there(&answered) {
            self.together(|duel| duel.take_off_table(answered.spot.unwrap(), Leaving::Negated, &[]));
        }
    }

    pub fn draw_cards(&mut self, side: Side, count: usize) {
        for _ in 0..count {
            self.draw(side);
        }
    }

    pub fn damage(&mut self, side: Side, amount: u16) {
        self.lose_life(side, amount);
    }

    /// Asks which of these cards, then goes on with the one picked.
    pub fn pick_card(&mut self, side: Side, cards: Vec<Card>, then: fn(&mut Duel, &Use, Card)) {
        if !cards.is_empty() {
            self.ask(side, Ask::Card(cards), Then::Picked(then));
        }
    }

    /// Lets a player take a monster that fits from their deck.
    pub fn search_deck(&mut self, side: Side, fits: fn(Stats) -> bool) {
        let fits = |&card: &Card| matches!(self.kind(card), Kind::Monster(stats) if fits(stats));
        let found: Vec<Card> = self[side].deck.iter().copied().filter(fits).collect();
        if found.is_empty() {
            self.shuffle_deck(side);
        }
        self.pick_card(side, found, |duel, by, card| {
            duel.deck_to_hand(by.user, card);
            duel.shuffle_deck(by.user);
        });
    }

    /// Takes the topmost of the same cards, whichever was picked.
    pub fn deck_to_hand(&mut self, side: Side, card: Card) {
        let place = self[side].deck.iter().position(|other| other.id == card.id);
        if let Some(card) = place.and_then(|place| self[side].deck.remove(place)) {
            self.add_to_hand(side, card);
        }
    }

    pub fn graveyard_to_hand(&mut self, card: Card) {
        if self.leave_graveyard(card) {
            self.add_to_hand(card.owner, card);
        }
    }

    /// The other player saw it, so the hand is shuffled.
    fn add_to_hand(&mut self, side: Side, card: Card) {
        self[side].hand.push(card);
        self[side].shuffle_hand = true;
        self.events.push(Event::ToHand { side, card });
    }

    fn leave_graveyard(&mut self, card: Card) -> bool {
        let graveyard = &mut self[card.owner].graveyard;
        let place = graveyard.iter().position(|&other| other == card);
        place.map(|place| graveyard.remove(place)).is_some()
    }

    pub fn shuffle_deck(&mut self, side: Side) {
        let player = &mut self.players[side as usize];
        self.random.shuffle_cards(player.deck.make_contiguous());
        self.events.push(Event::ShuffledDeck { side });
    }

    /// Brings a monster back to this player's side, in the position they pick.
    pub fn revive(&mut self, side: Side, card: Card) {
        if self[side].free_zone().is_some() && self[card.owner].graveyard.contains(&card) {
            self.ask(side, Ask::Position(card), Then::Summon(card));
        }
    }

    pub(crate) fn special_summon(&mut self, side: Side, card: Card, position: Position) {
        let Some(zone) = self[side].free_zone() else { return };
        if self.leave_graveyard(card) {
            self.put_monster(Spot { side, zone: Zone::Monster(zone) }, card, position, How::Special);
        }
    }
}

/// For questions with cards or places as answers.
impl From<Target> for Choice {
    fn from(target: Target) -> Self {
        target.spot.map_or(Choice::Card(target.card), Choice::Spot)
    }
}
