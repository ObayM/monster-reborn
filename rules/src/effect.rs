use crate::card::{Card, CardId, Frame, Kind, Race, Stats};
use crate::chain::Link;
use crate::duel::{Duel, Event, Position, Side};
use crate::fighting::{Fighting, PLAIN};
use crate::question::Choice;
use crate::table::{Leaving, Spot, State};
use crate::worth::Change;

/// What a card does. Most cards need one or two of these, the rest is `..NOTHING`.
#[derive(Clone, Copy)]
pub struct Rules {
    /// using a spell or trap
    pub activate: Option<Effect>,
    /// what its player can start in their main phase while it lies face up
    pub power: Option<Effect>,
    /// the other player can start that too
    pub is_shared: bool,
    /// what its player can start in their main phase by discarding it
    pub from_hand: Option<Effect>,
    /// what starts when it's turned face up
    pub flip: Option<Effect>,
    /// what starts by itself when something else happens to it
    pub on: &'static [(On, Effect)],
    /// how it fights
    pub fighting: Fighting,
    /// in the standby phase, when the battle phase ends, and in the end phase before cards are discarded
    pub standby: Option<Duty>,
    pub battle_end: Option<Duty>,
    pub end: Option<Duty>,
    /// for equip cards
    pub equip: Option<Equip>,
    /// what a monster's own effect does to it
    pub own_change: Option<fn(&Duel, Spot) -> Change>,
    /// what the card at the first spot does to the monster at the second while it works
    pub change: Option<fn(&Duel, Spot, Spot) -> Change>,
    /// the race that monster has instead
    pub makes: Option<Makes>,
    /// whether a card at the second spot doesn't work because of the one at the first
    pub negates: Option<Negates>,
    pub cannot_be_negated: bool,
    /// a trap that can be used on `Moment::Summoning`
    pub stops_summons: bool,
    /// whether spells do nothing to this monster
    pub ignores_spells: Option<fn(&Duel, Spot) -> bool>,
    /// a spell that can be used on monsters like that, though it does nothing to them. So can equip cards
    pub tries_all: bool,
    /// while it lies face down, some cards used on it turn it up instead and do nothing. See `Duel::is_turned_away`
    pub turns_away: bool,
    /// what can't be done while the card at this spot works
    pub forbids: Option<fn(&Duel, Spot, Act) -> bool>,
    /// what it does whenever a monster attacks while it works: where the card lies, and the attacker
    pub toll: Option<fn(&mut Duel, Spot, Spot)>,
    /// discarding it from the hand stops the damage its player takes when they're attacked
    pub shields: bool,
    /// whether the card at the second spot is destroyed when the one at the first leaves the table
    pub takes_along: Option<TakesAlong>,
    /// what it does to the monsters it's tied to
    pub tied_change: Option<fn(&Duel, Spot, Spot) -> Change>,
    /// how the card it's tied to has to leave the table for this one to be destroyed too
    pub goes_with: &'static [Leaving],
    /// a normal spell or trap that isn't used up at once
    pub stays: bool,
    /// a monster that can't be summoned or set the normal way
    pub special_only: Option<SpecialOnly>,
    /// when it can be summoned without the tributes it needs
    pub needs_no_tributes: Option<fn(&Duel, Side) -> bool>,
    pub summons_itself: Option<OwnSummon>,
    /// what a monster does instead while it lies among the spells, put on another one by this card
    pub as_equip: Option<&'static Rules>,
    /// whether the card at the first spot makes its opponent attack the monster at the second before others
    pub draws_attack: Option<fn(&Duel, Spot, Spot) -> bool>,
    /// whether to ask about this card after a summon and the like. After an attack every card counts
    pub fits: fn(&Moment) -> bool,
    /// what it does when it works again after another card kept it from that
    pub works_again: Option<fn(&mut Duel, Spot)>,
    /// what it does or counts the moment something happens while it works
    pub watches: Option<fn(&mut Duel, Spot, Event)>,
    /// what follows from that as soon as nothing else is going on
    pub settles: Option<Settling>,
    /// while it works cards go out of the duel instead of to a graveyard
    pub empties_graveyards: bool,
    /// whether everybody sees this player's hand while it works. A hand isn't shuffled then
    pub shows_hand: Option<fn(&Duel, Spot, Side) -> bool>,
    /// while it works nobody has to discard at the end of their turn
    pub no_hand_limit: bool,
    /// life points that using or setting a card from the hand costs both players while it works
    pub hand_toll: u16,
    /// it isn't a real card, and vanishes when it leaves the table
    pub is_token: bool,
    /// nobody can use or set it themselves
    pub is_unplayable: bool,
    /// whether its player wins the duel by having it here, in the hand or working on the table
    pub wins: Option<fn(&Duel, Spot) -> bool>,
}

pub type Makes = fn(&Duel, Spot, Spot) -> Option<Race>;
pub type Negates = fn(&Duel, Spot, Card, Spot) -> bool;
pub type TakesAlong = fn(&Duel, Spot, Spot, Leaving) -> bool;

pub const NOTHING: Rules = Rules {
    activate: None,
    power: None,
    is_shared: false,
    from_hand: None,
    flip: None,
    on: &[],
    fighting: PLAIN,
    standby: None,
    battle_end: None,
    end: None,
    equip: None,
    own_change: None,
    change: None,
    makes: None,
    negates: None,
    cannot_be_negated: false,
    stops_summons: false,
    ignores_spells: None,
    tries_all: false,
    turns_away: false,
    forbids: None,
    toll: None,
    shields: false,
    takes_along: None,
    tied_change: None,
    goes_with: &[],
    stays: false,
    special_only: None,
    needs_no_tributes: None,
    summons_itself: None,
    as_equip: None,
    draws_attack: None,
    fits: |_| false,
    works_again: None,
    watches: None,
    settles: None,
    empties_graveyards: false,
    shows_hand: None,
    no_hand_limit: false,
    hand_toll: 0,
    is_token: false,
    is_unplayable: false,
    wins: None,
};

/// A spell or trap that only does something when it's used.
pub const fn used(effect: Effect) -> Rules {
    Rules { activate: Some(effect), ..NOTHING }
}

/// A monster that does something when it's flipped.
pub const fn on_flip(effect: Effect) -> Rules {
    Rules { flip: Some(effect), ..NOTHING }
}

/// What other cards can do with a monster that's only special summoned. They bring it back only if it was out properly.
#[derive(Clone, Copy)]
pub enum SpecialOnly {
    /// they can't get it out of a hand or a deck
    ByItself,
    /// they can do what they want with it while this is true, and nothing otherwise
    With(fn(&Duel, Side) -> bool),
}

/// How a monster comes out of its player's hand on its own.
#[derive(Clone, Copy)]
pub struct OwnSummon {
    pub can: fn(&Duel, &Use) -> bool,
    /// the monsters given up for it, in this order
    pub tributes: &'static [Fits],
    /// anything else it costs. This also has to summon it
    pub pay: Option<fn(&mut Duel, &Use, Position)>,
    /// even by cards that stop summons
    pub is_unstoppable: bool,
}

/// To fill in the rest of it.
pub const COMES_OUT: OwnSummon = OwnSummon { can: |_, _| true, tributes: &[], pay: None, is_unstoppable: false };

/// What a monster's effect starts on.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum On {
    /// normal or flip summoned
    NormalSummoned,
    /// also special summoned, but always face up
    Summoned,
    /// it's switched to this position. Not when it's turned up, but a flip summon from defense position counts
    ToAttack,
    ToDefense,
    /// it goes from the table to the graveyard
    LeftTable,
    /// it leaves a monster zone face up, wherever it goes
    Left,
    /// it comes to the graveyard from anywhere
    Buried,
    BeatenInBattle,
    /// the other player's monster attacks it, and it's face up now
    Attacked,
    /// it attacked or was attacked and the damage is dealt, even when it's beaten
    Fought,
    /// the other player lost life points in a fight with it
    DealtDamage,
    OwnMonsterDealtDamage,
    /// a card on the table, when the other player's monster attacks or they draw
    OpponentAttacks,
    OpponentDrew,
    /// the opponent's card makes its owner discard it, or sends it from the deck to the graveyard
    Discarded,
    DiscardedFromDeck,
    /// a player draws it after the opponent hid it in their deck
    Drawn,
}

/// Something a card does every turn while it's face up. Cards with a lower order go first, those with the same
/// one as they lie on the table.
#[derive(Clone, Copy)]
pub struct Duty {
    pub order: u8,
    /// it does it from the graveyard instead
    pub in_graveyard: bool,
    pub run: fn(&mut Duel, &Use),
}

/// Something a card does by itself between other things. Cards with a lower order go first.
#[derive(Clone, Copy)]
pub struct Settling {
    pub order: u8,
    /// whether anything happened
    pub run: fn(&mut Duel, &Use) -> bool,
}

#[derive(Clone, Copy)]
pub struct Equip {
    /// whether the card at the first spot can be on the monster at the second
    pub fits: fn(&Duel, Spot, Spot) -> bool,
    /// it stays even when the monster doesn't fit any more
    pub sticks: bool,
    /// what the card at the first spot does to the monster at the second
    pub change: fn(&Duel, Spot, Spot) -> Change,
}

/// Things that cards can forbid.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Act {
    /// not even going on with an attack that was already declared
    Attack(Spot),
    /// after another monster of its player did
    AttackToo,
    DeclareAttack(Spot),
    /// without that the monster is no target, and doesn't protect its player either
    BeAttacked(Spot),
    /// being equipped with anything
    Carry(Spot),
    ChangePosition(Spot),
    /// it's turned up, but destroyed instead of summoned
    FlipSummon(Spot),
    /// a monster that lies face down. It's turned up instead
    FaceDown,
    Tribute(Spot),
    /// for a normal summon
    TributeForSummon(Spot),
    /// picking this card for the effect of the other one
    Target(Spot, Card),
    /// also a flip summon. Setting is always allowed
    NormalSummon(Side),
    SpecialSummon(Side),
    /// a token that comes by itself every turn
    SummonToken(Side),
    /// taking cards in graveyards out of the duel
    RemoveBuried(Side),
    Use(Card),
    /// keeping a monster that changed sides because of this card
    Keep(CardId),
    /// summoning or setting this card. It can't come out by a fusion, a ritual or the like either
    Play(Card),
    /// by its own rules
    SummonItself(Card),
    /// putting a monster into this zone
    UseZone(Spot),
    /// using a spell from the hand, or in the turn it was set
    UseAtOnce,
    /// paying for a card with this one from the hand
    DiscardAsCost(Card),
    /// damage to this player in battle
    BattleDamage(Side),
}

/// Cards that others can keep from working until the turn ends.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Group {
    /// also everything else that works like one
    Equips,
    FieldSpells,
    LastingSpells,
    LastingTraps,
}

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
        let card = self.card_at(spot)?;
        if spot.monster_zone().is_some() && !self.kind(card).is_monster() {
            return None;
        }
        if self.is_monster_on_another(spot) {
            self.state(spot)?.laid_by.and_then(|by| self.rules(by).as_equip)
        } else {
            Some(self.rules(card))
        }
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
        self.all_targets(by).first().copied()
    }

    pub fn all_targets(&self, by: &Use) -> Vec<Spot> {
        let still_there = |target: &Target| target.spot.filter(|&spot| self.card_at(spot) == Some(target.card));
        by.targets.iter().filter_map(still_there).collect()
    }

    /// All the places the card that's being used works on.
    pub fn fitting(&self, by: &Use) -> Vec<Spot> {
        self.targets(by).iter().filter_map(|target| target.spot).collect()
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

    /// Where the target lies, unless it turns the card that's being used away.
    pub fn reach_target(&mut self, by: &Use) -> Option<Spot> {
        if self.is_turned_away(by) {
            return None;
        }
        self.target(by)
    }

    /// Whether a face-down monster turns up instead of being the target. The card then does nothing.
    pub fn is_turned_away(&mut self, by: &Use) -> bool {
        let Some(target) = self.target(by) else { return false };
        let turns_away = self.rules_at(target).is_some_and(|rules| rules.turns_away) && !self.is_face_up(target);
        if !turns_away || !self.card_at(target).is_some_and(|card| self.allows(Act::Use(card))) {
            return false;
        }
        if !self.is_defending(target) {
            self.switch_to(target, Position::Set);
        }
        self.turn_up_as_it_lies(target);
        if let Some(link) = self.chain.last_mut() {
            (link.is_negated, link.is_destroyed, link.is_used_up) = (true, true, true);
        }
        true
    }

    /// Fusion and ritual monsters are all like that.
    pub fn special_only(&self, card: Card) -> Option<SpecialOnly> {
        let is_made = matches!(self.printed(card).frame, Frame::Fusion | Frame::Ritual);
        self.rules(card).special_only.or(is_made.then_some(SpecialOnly::ByItself))
    }

    /// Whether a card of this player can summon a monster from the hand or deck, as far as the monster itself goes.
    pub fn is_summonable(&self, side: Side, card: Card) -> bool {
        self.kind(card).is_monster()
            && match self.special_only(card) {
                None => true,
                Some(SpecialOnly::ByItself) => false,
                Some(SpecialOnly::With(is_fine)) => is_fine(self, side),
            }
    }

    /// Whether a card of this player can bring a monster back from the graveyard.
    pub fn is_revivable(&self, side: Side, card: Card) -> bool {
        self.kind(card).is_monster()
            && match self.special_only(card) {
                None => true,
                Some(SpecialOnly::ByItself) => self.revivable.contains(&card),
                Some(SpecialOnly::With(is_fine)) => self.revivable.contains(&card) && is_fine(self, side),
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

    /// Whether no card on the table forbids this.
    pub fn allows(&self, act: Act) -> bool {
        let is_beyond = |from| match act {
            Act::Attack(spot) | Act::DeclareAttack(spot) => self.card_at(from).is_some_and(|card| self.ignores(spot, card)),
            _ => false,
        };
        let forbids = |from| self.rules_at(from).and_then(|rules| rules.forbids).is_some_and(|forbids| forbids(self, from, act));
        let is_no_target = matches!(act, Act::Target(spot, card) if !self.can_try(spot, card));
        !is_no_target && !self.marks_forbid(act) && !self.working().any(|from| forbids(from) && !is_beyond(from))
    }

    /// Whether spells do nothing to the monster here.
    pub fn ignores_spells(&self, spot: Spot) -> bool {
        let ignores = self.rules_at(spot).and_then(|rules| rules.ignores_spells);
        ignores.is_some_and(|ignores| self.is_face_up(spot) && self.state(spot).is_some_and(|state| !state.negated) && ignores(self, spot))
    }

    /// Whether this card does nothing to the monster here.
    pub(crate) fn ignores(&self, spot: Spot, card: Card) -> bool {
        matches!(self.kind(card), Kind::Spell(_)) && self.ignores_spells(spot)
    }

    /// Whether this card can go at the monster here, even if it does nothing to it.
    pub(crate) fn can_try(&self, spot: Spot, card: Card) -> bool {
        let rules = self.rules(card);
        rules.tries_all || rules.equip.is_some() || !self.ignores(spot, card)
    }

    /// Whether what happens now is done by a card that does nothing to the monster here.
    pub(crate) fn is_out_of_reach(&self, spot: Spot) -> bool {
        self.duty_of.is_none() && self.working_link().is_some_and(|link| self.ignores(spot, link.by.card))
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
