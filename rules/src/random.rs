use crate::card::Card;
use std::collections::VecDeque;

/// A small random number generator, so the same seed always gives the same duel.
#[derive(Clone, Debug)]
pub struct Random {
    state: u64,
    /// what happened in a duel that was played elsewhere: shuffles by serial, and coins and dice with their limit
    shuffles: VecDeque<Vec<u8>>,
    rolls: VecDeque<(usize, usize)>,
}

impl Random {
    pub fn new(seed: u64) -> Self {
        Random { state: seed, shuffles: VecDeque::new(), rolls: VecDeque::new() }
    }

    pub(crate) fn expect_shuffle(&mut self, serials: Vec<u8>) {
        self.shuffles.push_back(serials);
    }

    pub(crate) fn expect_roll(&mut self, limit: usize, value: usize) {
        self.rolls.push_back((limit, value));
    }

    pub(crate) fn still_expected(&self) -> usize {
        self.shuffles.len() + self.rolls.len()
    }

    /// Coins, dice and cards picked at random.
    pub(crate) fn roll(&mut self, limit: usize) -> usize {
        match self.rolls.pop_front_if(|(expected, _)| *expected == limit) {
            Some((_, value)) => value,
            None => self.below(limit),
        }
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
        match self.shuffles.pop_front() {
            Some(order) => cards.sort_by_key(|card| order.iter().position(|&serial| serial == card.serial)),
            None => self.shuffle(cards),
        }
    }
}
