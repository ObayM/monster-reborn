use crate::card::{Card, Kind, Stats};
use crate::chain::Link;
use crate::duel::{Duel, Event, Position, Side};
use crate::question::Choice;
use crate::rules::Rules;
use crate::table::{Spot, State, Zone};

/// Something that goes on the chain.
#[derive(Clone, Copy)]
pub struct Effect {
    /// whether it makes sense now. The cost and having a target are checked anyway
    pub can_use: fn(&Duel, &Use) -> bool,
    pub cost: Cost,
    pub target: Targets,
    /// what else is asked after that
    pub also: Targets,
    pub once_a_turn: bool,
    /// a monster's effect that can answer other cards, like a quick-play spell
    pub is_quick: bool,
    /// it's used in the standby phase instead of the main phase, whoever's turn it is
    pub in_standby: bool,
    /// it runs even when it's negated, like putting an equip card on its monster
    pub always_runs: bool,
    pub run: fn(&mut Duel, &Use),
}

/// To fill in the rest of an effect.
pub const EFFECT: Effect = Effect {
    can_use: |_, _| true,
    cost: Cost::Free,
    target: Targets::None,
    also: Targets::None,
    once_a_turn: false,
    is_quick: false,
    in_standby: false,
    always_runs: false,
    run: |_, _| {},
};

#[derive(Clone, Copy)]
pub enum Cost {
    Free,
    Life(u16),
    Discard(usize),
    /// one card like this
    DiscardOne(fn(&Duel, Card) -> bool),
    /// so many own monsters that fit
    Tribute(usize, Fits),
    /// this if the player wants to, for a card that just left the table. Otherwise the effect doesn't happen
    Offer(&'static Cost),
    /// what the card's power costs, if the player can and wants to use it right away. Otherwise the card is only laid down
    PowerNow,
    /// something else that `can_use` checks
    Other(fn(&mut Duel, &Use)),
}

pub type Fits = fn(&Duel, &Use, Spot) -> bool;

/// What has to be picked when the card is used.
#[derive(Clone, Copy)]
pub enum Targets {
    None,
    OnTable(Fits),
    InGraveyard(fn(&Duel, &Use, Card) -> bool),
    /// up to so many on the table, asking before each one
    UpTo(usize, Fits),
    /// one on the table for each of these
    Each(&'static [Fits]),
    /// everything on the table that fits. Nothing is picked, see `Duel::fitting`
    All(Fits),
    /// the player who uses it or the other one, `Use::player` says who. Another card can turn it around
    User,
    Opponent,
    /// one of the two, whoever uses it picks
    Player,
    /// one of so many things the card can do, `Use::option` says which
    Option(usize),
    /// something else has to be decided
    Ask(fn(&mut Duel, &Use)),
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
    /// it was out already, and goes on working meanwhile
    pub is_power: bool,
    pub effect: &'static Effect,
    /// what it's used on, if something just happened
    pub moment: Option<Moment>,
    /// the link of the chain it answers
    pub answers: Option<usize>,
    pub targets: Vec<Target>,
    /// who a card is for that goes at one of the players
    pub player: Side,
    /// which of the things it can do was picked
    pub option: usize,
    /// `State::is_spent` when it left the table
    pub was_spent: bool,
    /// the monsters given up for it, as they were on the table
    pub tributes: Vec<(Card, Stats)>,
}

impl Targets {
    /// Whether it needs cards to pick from.
    pub(crate) fn are_cards(self) -> bool {
        matches!(self, Targets::OnTable(_) | Targets::InGraveyard(_) | Targets::UpTo(..) | Targets::Each(_) | Targets::All(_))
    }
}

impl Use {
    pub(crate) fn new(card: Card, user: Side, spot: Option<Spot>, effect: &'static Effect) -> Self {
        let player = if matches!(effect.target, Targets::Opponent) { user.other() } else { user };
        Use {
            card,
            user,
            spot,
            is_power: false,
            effect,
            moment: None,
            answers: None,
            targets: Vec::new(),
            player,
            option: 0,
            was_spent: false,
            tributes: Vec::new(),
        }
    }
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum How {
    Normal,
    Flip,
    Special,
    /// a monster that brings itself out of the hand, which also is a special summon
    Own,
}

/// Something that happened and that cards can be used on.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Moment {
    DrawPhaseOver,
    EndPhase,
    BattleEnds,
    /// a monster lies on the table and can be stopped before it counts as summoned
    Summoning(Spot),
    Summoned {
        spot: Spot,
        card: Card,
        how: How,
    },
    Set(Spot),
    Attack {
        attacker: Spot,
        target: Option<Spot>,
    },
    /// the attack goes on and its target is face up now
    Met {
        attacker: Spot,
        target: Option<Spot>,
    },
    /// what the attack and the monster against it are worth is settled
    Compared {
        attack: u16,
        opposing: u16,
    },
    BattleDamage(Side),
    Damage(Side),
    GainedLife(Side),
    DestroyedInBattle {
        card: Card,
        from: Spot,
        position: Position,
    },
    LeftTable {
        card: Card,
        from: Spot,
        /// whose card did it, or whoever had it there
        by: Side,
        /// it got to the graveyard, and not because it was negated
        is_buried: bool,
    },
    /// a card was destroyed in a hand or a deck
    ThrownAway,
    /// by this player
    Discarded(Side),
    DiscardedFromDeck(Side),
    Drew(Side),
    Equipped,
}

impl Moment {
    pub(crate) fn is_of_fight(&self) -> bool {
        matches!(self, Moment::Met { .. } | Moment::Compared { .. } | Moment::BattleDamage(_) | Moment::DestroyedInBattle { .. })
    }
}

/// What a card can look at to decide something.
impl Duel {
    pub fn kind(&self, card: Card) -> Kind {
        self.cards.info(card.id).kind
    }

    pub fn name(&self, card: Card) -> &str {
        &self.cards.info(card.id).name
    }

    pub fn rules(&self, card: Card) -> &'static Rules {
        self.cards.info(card.id).rules
    }

    /// What the card in this place does there. A spell or trap laid down like a monster does nothing.
    pub fn rules_at(&self, spot: Spot) -> Option<&'static Rules> {
        self.rules_there(spot, self.card_at(spot)?)
    }

    pub(crate) fn rules_there(&self, spot: Spot, card: Card) -> Option<&'static Rules> {
        let is_monster = self.kind(card).is_monster();
        match spot.zone {
            Zone::Monster(_) => is_monster.then(|| self.rules(card)),
            Zone::Spell(_) | Zone::Field if is_monster => self.state(spot)?.laid_by.and_then(|by| self.rules(by).as_equip),
            _ => Some(self.rules(card)),
        }
    }

    /// What's printed on a monster, nothing for other cards.
    pub fn printed(&self, card: Card) -> Stats {
        match self.kind(card) {
            Kind::Monster(stats) => stats,
            _ => Stats::default(),
        }
    }

    /// Whether the card that's being used still lies where it was.
    pub fn is_there(&self, by: &Use) -> bool {
        by.spot.is_some_and(|spot| self.card_at(spot) == Some(by.card))
    }

    /// What's remembered about the card that's being used, also when it was just beaten in the fight going on.
    pub fn own_state(&mut self, by: &Use) -> Option<&mut State> {
        let spot = by.spot?;
        if self.is_there(by) {
            return self.state_mut(spot);
        }
        let beaten = self.fight.as_mut()?.beaten.iter_mut().find(|(from, monster)| *from == spot && monster.card == by.card);
        beaten.map(|(_, monster)| &mut monster.state)
    }

    /// The card this one answers.
    pub fn answered(&self, by: &Use) -> Option<&Link> {
        self.chain.get(by.answers?)
    }

    /// The card this one answers does nothing. It stays where it is until the chain is over.
    pub fn negate(&mut self, by: &Use) {
        if let Some(link) = by.answers.and_then(|i| self.chain.get_mut(i)) {
            link.is_negated = true;
            self.events.push(Event::Negated { card: link.by.card });
        }
    }

    /// The card this one answers does nothing and is destroyed.
    pub fn negate_and_destroy(&mut self, by: &Use) {
        self.negate(by);
        let Some(link) = by.answers.and_then(|i| self.chain.get_mut(i)) else { return };
        link.is_destroyed = true;
        let answered = link.by.clone();
        if let Some(spot) = answered.spot.filter(|_| self.is_there(&answered)) {
            self.destroy_negated(spot);
        }
    }

    /// The card this one answers can't destroy any other trap of this player.
    pub fn be_decoy(&mut self, by: &Use) {
        if let Some(link) = by.answers.and_then(|i| self.chain.get_mut(i)) {
            link.decoy = by.spot;
        }
    }

    /// The card this one answers goes at something else instead.
    pub fn redirect(&mut self, by: &Use, target: Target) {
        if let Some(link) = by.answers.and_then(|i| self.chain.get_mut(i)) {
            link.by.targets = vec![target];
        }
    }

    /// The card this one answers is for the other player instead.
    pub fn turn_around(&mut self, by: &Use) {
        if let Some(link) = by.answers.and_then(|i| self.chain.get_mut(i)) {
            link.by.player = link.by.player.other();
        }
    }
}

/// A card in a graveyard.
impl From<Card> for Target {
    fn from(card: Card) -> Self {
        Target { card, spot: None }
    }
}

/// For questions with cards or places as answers.
impl From<Target> for Choice {
    fn from(target: Target) -> Self {
        target.spot.map_or(Choice::Card(target.card), Choice::Spot)
    }
}
