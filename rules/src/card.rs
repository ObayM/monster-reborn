use crate::cards;
use crate::duel::Side;
use crate::effect::Rules;
use std::sync::Arc;

pub type CardId = u16;

/// One of the cards being played with. The serial tells apart copies of the same card.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct Card {
    pub serial: u8,
    pub id: CardId,
    /// whose deck it came from
    pub owner: Side,
}

#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum Attribute {
    Light,
    Dark,
    Water,
    Fire,
    #[default]
    Earth,
    Wind,
}

#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum Race {
    Dragon,
    Zombie,
    Fiend,
    Pyro,
    SeaSerpent,
    Rock,
    Machine,
    Fish,
    Dinosaur,
    Insect,
    Beast,
    BeastWarrior,
    Plant,
    Aqua,
    #[default]
    Warrior,
    WingedBeast,
    Fairy,
    Spellcaster,
    Thunder,
    Reptile,
}

impl Attribute {
    pub const ALL: [Attribute; 6] =
        [Attribute::Light, Attribute::Dark, Attribute::Water, Attribute::Fire, Attribute::Earth, Attribute::Wind];
}

impl Race {
    pub const ALL: [Race; 20] = {
        use Race::*;
        [
            Dragon,
            Zombie,
            Fiend,
            Pyro,
            SeaSerpent,
            Rock,
            Machine,
            Fish,
            Dinosaur,
            Insect,
            Beast,
            BeastWarrior,
            Plant,
            Aqua,
            Warrior,
            WingedBeast,
            Fairy,
            Spellcaster,
            Thunder,
            Reptile,
        ]
    };
}

/// What kind of monster card it is.
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub enum Frame {
    #[default]
    Normal,
    Effect,
    Fusion,
    Ritual,
}

/// What a monster is worth. On the table other cards can change it.
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub struct Stats {
    pub frame: Frame,
    pub race: Race,
    pub attribute: Attribute,
    pub level: u8,
    pub attack: u16,
    pub defense: u16,
}

impl Stats {
    pub fn tributes_needed(self) -> usize {
        match self.level {
            0..=4 => 0,
            5..=6 => 1,
            _ => 2,
        }
    }
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Spell {
    Normal,
    Quick,
    Ritual,
    Equip,
    Field,
    Lasting,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Trap {
    Normal,
    Counter,
    Lasting,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Kind {
    Monster(Stats),
    Spell(Spell),
    Trap(Trap),
}

impl Kind {
    pub fn is_monster(self) -> bool {
        matches!(self, Kind::Monster(_))
    }

    /// Whether it stays on the table after it was used.
    pub fn stays(self) -> bool {
        matches!(self, Kind::Monster(_) | Kind::Spell(Spell::Equip | Spell::Field | Spell::Lasting) | Kind::Trap(Trap::Lasting))
    }

    /// Only cards that are as fast can answer it, and only those from 2 on answer at all.
    pub fn speed(self) -> u8 {
        match self {
            Kind::Trap(Trap::Counter) => 3,
            Kind::Trap(_) | Kind::Spell(Spell::Quick) => 2,
            _ => 1,
        }
    }
}

/// What a card is and what it does.
#[derive(Clone)]
pub struct CardInfo {
    pub name: String,
    pub kind: Kind,
    pub rules: &'static Rules,
}

impl CardInfo {
    /// The name decides what the card does.
    pub fn new(name: &str, kind: Kind) -> Self {
        CardInfo { name: name.into(), kind, rules: cards::rules_of(name) }
    }
}

/// All the cards there are, by id.
#[derive(Clone)]
pub struct CardTable(Arc<[CardInfo]>);

impl CardTable {
    pub fn new(cards: Vec<CardInfo>) -> Self {
        CardTable(cards.into())
    }

    pub fn info(&self, id: CardId) -> &CardInfo {
        &self.0[id as usize]
    }

    /// The first place is no card.
    pub fn ids(&self) -> impl Iterator<Item = CardId> {
        1..self.0.len() as CardId
    }
}
