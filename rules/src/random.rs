use crate::card::Card;
use std::collections::VecDeque;

/// A small random number generator, so the same seed always gives the same duel.
#[derive(Clone, Debug)]
pub struct Random {
    state: u64,
    recorded: VecDeque<Vec<u8>>,
}

impl Random {
    pub fn new(seed: u64) -> Self {
        Random { state: seed, recorded: VecDeque::new() }
    }

    pub(crate) fn expect_shuffle(&mut self, serials: Vec<u8>) {
        self.recorded.push_back(serials);
    }

    pub fn below(&mut self, limit: usize) -> usize {
        self.state = self.state.wrapping_add(0x9e37_79b9_7f4a_7c15);
        let mut x = self.state;
        x = (x ^ x >> 30).wrapping_mul(0xbf58_476d_1ce4_e5b9);
        x = (x ^ x >> 27).wrapping_mul(0x94d0_49bb_1331_11eb);
        ((x ^ x >> 31) % limit as u64) as usize
    }

    pub fn shuffle<T>(&mut self, items: &mut [T]) {
        for i in (1..items.len()).rev() {
            items.swap(i, self.below(i + 1));
        }
    }

    pub(crate) fn shuffle_cards(&mut self, cards: &mut [Card]) {
        match self.recorded.pop_front() {
            Some(order) => cards.sort_by_key(|card| order.iter().position(|&serial| serial == card.serial)),
            None => self.shuffle(cards),
        }
    }
}
