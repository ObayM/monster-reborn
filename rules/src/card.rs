use std::sync::Arc;

pub type CardId = u16;

/// One of the cards being played with. The serial tells apart copies of the same card.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct Card {
    pub serial: u8,
    pub id: CardId,
}

/// What is printed on a monster.
#[derive(Clone, Copy, Debug, Default, PartialEq, Eq)]
pub struct Stats {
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

/// All the cards there are, by id.
#[derive(Clone, Debug)]
pub struct CardTable(Arc<[Stats]>);

impl CardTable {
    pub fn new(cards: Vec<Stats>) -> Self {
        CardTable(cards.into())
    }

    pub fn stats(&self, id: CardId) -> Stats {
        self.0[id as usize]
    }
}
