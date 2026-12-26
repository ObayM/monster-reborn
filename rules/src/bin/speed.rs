//! speed [DUELS]: how many random duels a second one core plays

use rules::{Card, CardInfo, CardTable, Duel, Kind, Move, Random, Side, Stats};
use std::time::Instant;

fn main() {
    let duels: u64 = std::env::args().nth(1).and_then(|n| n.parse().ok()).unwrap_or(20_000);
    let mut random = Random::new(1);
    let mut monster = || {
        let stats = Stats {
            level: [3, 4, 4, 4, 4, 5, 6, 7][random.below(8)],
            attack: random.below(26) as u16 * 100,
            defense: random.below(26) as u16 * 100,
            ..Stats::default()
        };
        CardInfo::new("", Kind::Monster(stats))
    };
    let cards = CardTable::new((0..400).map(|_| monster()).collect());
    let began = Instant::now();
    let (mut moves, mut turns) = (0u64, 0u64);
    for seed in 0..duels {
        let mut random = Random::new(seed);
        let mut card = |i: u8, owner: Side| Card { serial: i * 2 + owner as u8, id: random.below(400) as u16, owner };
        let decks = [Side::A, Side::B].map(|owner| (0..40).map(|i| card(i, owner)).collect::<Vec<_>>().into());
        let mut duel = Duel::new(cards.clone(), decks, if seed % 2 == 0 { Side::A } else { Side::B }, random.clone());
        while duel.outcome().is_none() {
            let legal = duel.legal_moves();
            let busy = legal.iter().filter(|m| !matches!(m, Move::EndTurn | Move::EndBattle | Move::ChangePosition { .. })).count();
            let pick = if busy > 0 && random.below(100) < 85 { random.below(busy) } else { random.below(legal.len()) };
            duel.play(legal[pick]).expect("a legal move");
            duel.take_events();
            moves += 1;
        }
        turns += duel.turn() as u64;
    }
    let seconds = began.elapsed().as_secs_f64();
    println!(
        "{:.0} duels a second, {:.0} turns and {:.0} moves in each",
        duels as f64 / seconds,
        turns as f64 / duels as f64,
        moves as f64 / duels as f64
    );
}
