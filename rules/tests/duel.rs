use rules::*;

const SMALL: CardId = 0; // 1000/1000
const STRONG: CardId = 1; // 1800/1000
const WALL: CardId = 2; // 0/2000
const FIVE: CardId = 3; // one tribute
const SEVEN: CardId = 4; // two tributes

fn cards() -> CardTable {
    let card = |level, attack, defense| CardInfo::new("", Kind::Monster(Stats { level, attack, defense, ..Stats::default() }));
    CardTable::new(vec![card(4, 1000, 1000), card(4, 1800, 1000), card(1, 0, 2000), card(5, 2000, 1500), card(7, 2500, 2100)])
}

/// Each deck is 40 cards, the given ones on top and small monsters below.
fn duel(tops: [&[CardId]; 2]) -> Duel {
    let deck = |owner: Side| -> Deck {
        let ids = tops[owner as usize].iter().copied().chain(std::iter::repeat(SMALL)).take(40);
        ids.enumerate().map(|(i, id)| Card { serial: i as u8 * 2 + owner as u8, id, owner }).collect::<Vec<_>>().into()
    };
    Duel::new(cards(), [deck(Side::A), deck(Side::B)], Side::A, Random::new(1))
}

fn own(zone: usize) -> Spot {
    Spot::monster(Side::A, zone)
}

fn summon(hand: usize) -> Move {
    Move::Summon { hand, tributes: Tributes::None }
}

fn set(hand: usize) -> Move {
    Move::Set { hand, tributes: Tributes::None }
}

fn play(duel: &mut Duel, moves: &[Move]) {
    for &a_move in moves {
        duel.play(a_move).unwrap();
    }
}

/// Ends the turn, discarding from the front when there are too many cards.
fn pass(duel: &mut Duel) {
    play(duel, &[Move::EndTurn]);
    while duel.phase() == Phase::End {
        play(duel, &[Move::Discard { hand: 0 }]);
    }
}

fn graves(duel: &Duel) -> [usize; 2] {
    [Side::A, Side::B].map(|side| duel[side].graveyard.len())
}

/// A summons or sets its first card, B attacks it with its own first card.
fn fight(defender: CardId, position: fn(usize) -> Move, attacker: CardId) -> Duel {
    let mut duel = duel([&[defender], &[attacker]]);
    play(&mut duel, &[position(0), Move::EndTurn, summon(0), Move::BeginBattle, Move::Attack { zone: 0, target: Some(0) }]);
    duel
}

#[test]
fn begins_with_five_cards_and_a_draw() {
    let duel = duel([&[], &[]]);
    assert_eq!(
        [Side::A, Side::B].map(|side| (duel[side].life, duel[side].hand.len(), duel[side].deck.len())),
        [(8000, 6, 34), (8000, 5, 35)]
    );
}

#[test]
fn no_battle_in_the_first_turn() {
    let mut duel = duel([&[], &[]]);
    play(&mut duel, &[summon(0)]);
    assert_eq!(duel.play(Move::BeginBattle), Err(IllegalMove(Move::BeginBattle)));
}

#[test]
fn one_summon_a_turn() {
    let mut duel = duel([&[], &[]]);
    play(&mut duel, &[summon(0)]);
    assert_eq!(duel.legal_moves(), [Move::EndTurn]);
}

#[test]
fn fights() {
    let results = [
        (fight(SMALL, summon, STRONG), [7200, 8000], [1, 0]),
        (fight(STRONG, summon, SMALL), [8000, 7200], [0, 1]),
        (fight(SMALL, summon, SMALL), [8000, 8000], [1, 1]),
        (fight(WALL, summon, WALL), [8000, 8000], [0, 0]),
        (fight(SMALL, set, STRONG), [8000, 8000], [1, 0]),
        (fight(SMALL, set, SMALL), [8000, 8000], [0, 0]),
        (fight(WALL, set, STRONG), [8000, 7800], [0, 0]),
    ];
    for (i, (duel, life, grave)) in results.iter().enumerate() {
        assert_eq!(([duel[Side::A].life, duel[Side::B].life], graves(duel)), (*life, *grave), "fight {i}");
    }
}

#[test]
fn a_set_monster_is_turned_up_by_an_attack() {
    assert_eq!(fight(WALL, set, STRONG)[Side::A].monsters[0].as_ref().unwrap().position, Position::Defense);
}

#[test]
fn big_monsters_need_tributes() {
    let mut duel = duel([&[SMALL, FIVE, SEVEN], &[]]);
    let in_hand = |duel: &Duel, id| duel[Side::A].hand.iter().position(|card| card.id == id).unwrap();
    play(&mut duel, &[summon(0)]);
    pass(&mut duel);
    pass(&mut duel);
    let seven = in_hand(&duel, SEVEN);
    assert!(duel.play(Move::Summon { hand: seven, tributes: Tributes::Two(own(0), own(0)) }).is_err());
    let five = in_hand(&duel, FIVE);
    play(&mut duel, &[Move::Summon { hand: five, tributes: Tributes::One(own(0)) }]);
    assert_eq!(duel[Side::A].monsters[0].as_ref().unwrap().card.id, FIVE);
    assert_eq!(graves(&duel), [1, 0]);
    pass(&mut duel);
    pass(&mut duel);
    let small = in_hand(&duel, SMALL);
    play(&mut duel, &[summon(small)]);
    pass(&mut duel);
    pass(&mut duel);
    let seven = in_hand(&duel, SEVEN);
    play(&mut duel, &[Move::Summon { hand: seven, tributes: Tributes::Two(own(1), own(0)) }]);
    assert_eq!(duel[Side::A].monsters[1].as_ref().unwrap().card.id, SEVEN);
    assert_eq!(duel[Side::A].occupied().count(), 1);
}

#[test]
fn a_full_hand_has_to_discard() {
    let mut duel = duel([&[], &[]]);
    play(&mut duel, &[Move::EndTurn, Move::EndTurn, Move::EndTurn]);
    assert_eq!((duel.active(), duel.legal_moves().len()), (Side::A, 7));
    play(&mut duel, &[Move::Discard { hand: 3 }]);
    assert_eq!((duel.active(), duel[Side::A].hand.len()), (Side::B, 6));
}

#[test]
fn an_empty_deck_loses() {
    let mut duel = duel([&[], &[]]);
    while duel.outcome().is_none() {
        duel.play(*duel.legal_moves().last().unwrap()).unwrap();
    }
    assert_eq!((duel.outcome(), duel.turn()), (Some(Outcome::Won(Side::B)), 70));
    assert!(duel.legal_moves().is_empty());
}
