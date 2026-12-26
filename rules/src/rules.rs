use crate::card::{Card, CardId, Race};
use crate::duel::{Duel, Event, Position, Side};
use crate::effect::{Effect, Fits, Moment, Use};
use crate::fighting::{Fighting, PLAIN};
use crate::leaving::Leaving;
use crate::table::Spot;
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
