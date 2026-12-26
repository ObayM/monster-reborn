use rules::*;

const FILLER: CardId = 0; // 1000/1000
const STRONG: CardId = 1; // 1800/1000, dark dragon
const HOLE: CardId = 2;
const TYPHOON: CardId = 3;
const MIRROR_FORCE: CardId = 4;
const TRAP_HOLE: CardId = 5;
const SWORD: CardId = 6;
const PENDANT: CardId = 7;
const MAGICIAN: CardId = 8;
const MOUNTAIN: CardId = 9;
const TOOLS: CardId = 10;
const JAMMER: CardId = 11;
const BIND: CardId = 12;
const SANGAN: CardId = 13;
const REBORN: CardId = 14;
const POT: CardId = 15;
const PROHIBITION: CardId = 16;
const ORDER: CardId = 17;
const PIECES: [CardId; 5] = [18, 19, 20, 21, 22];
const PETIT_MOTH: CardId = 23;
const COCOON: CardId = 24;
const SCARY_MOTH: CardId = 25;
const GREAT_MOTH: CardId = 26;
const GREATEST_MOTH: CardId = 27;

fn cards() -> CardTable {
    let monster = |name, attack, defense| {
        CardInfo::new(
            name,
            Kind::Monster(Stats { frame: Frame::Normal, level: 4, attack, defense, race: Race::Fiend, attribute: Attribute::Light }),
        )
    };
    let strong = Stats { frame: Frame::Normal, level: 4, attack: 1800, defense: 1000, race: Race::Dragon, attribute: Attribute::Dark };
    let spell = |name, kind| CardInfo::new(name, Kind::Spell(kind));
    let trap = |name, kind| CardInfo::new(name, Kind::Trap(kind));
    CardTable::new(vec![
        monster("", 1000, 1000),
        CardInfo::new("Luster Dragon", Kind::Monster(strong)),
        spell("Dark Hole", Spell::Normal),
        spell("Mystical Space Typhoon", Spell::Quick),
        trap("Mirror Force", Trap::Normal),
        trap("Trap Hole", Trap::Normal),
        spell("Sword of Dark Destruction", Spell::Equip),
        spell("Black Pendant", Spell::Equip),
        monster("Magician of Faith", 300, 400),
        spell("Mountain", Spell::Field),
        trap("Seven Tools of the Bandit", Trap::Counter),
        trap("Magic Jammer", Trap::Counter),
        trap("Gravity Bind", Trap::Lasting),
        monster("Sangan", 1000, 600),
        spell("Monster Reborn", Spell::Normal),
        spell("Pot of Greed", Spell::Normal),
        spell("Prohibition", Spell::Lasting),
        trap("Imperial Order", Trap::Lasting),
        monster("Exodia the Forbidden One", 1000, 1000),
        monster("Left Arm of the Forbidden One", 200, 300),
        monster("Left Leg of the Forbidden One", 200, 300),
        monster("Right Arm of the Forbidden One", 200, 300),
        monster("Right Leg of the Forbidden One", 200, 300),
        monster("Petit Moth", 300, 200),
        monster("Cocoon of Evolution", 0, 2000),
        monster("Scary Moth", 2300, 1800),
        monster("Great Moth", 2600, 2500),
        monster("Perfectly Ultimate Great Moth", 3500, 3000),
    ])
}

fn duel(tops: [&[CardId]; 2]) -> Duel {
    let deck = |owner: Side| -> Deck {
        let ids = tops[owner as usize].iter().copied().chain(std::iter::repeat(FILLER)).take(40);
        ids.enumerate().map(|(i, id)| Card { serial: i as u8 * 2 + owner as u8, id, owner }).collect::<Vec<_>>().into()
    };
    Duel::new(cards(), [deck(Side::A), deck(Side::B)], Side::A, Random::new(1))
}

fn in_hand(duel: &Duel, side: Side, id: CardId) -> usize {
    duel[side].hand.iter().position(|card| card.id == id).expect("not in the hand")
}

fn summon(duel: &mut Duel, id: CardId) {
    let hand = in_hand(duel, duel.active(), id);
    duel.play(Move::Summon { hand, tributes: Tributes::None }).unwrap();
}

fn set(duel: &mut Duel, id: CardId) {
    let hand = in_hand(duel, duel.active(), id);
    duel.play(Move::Set { hand, tributes: Tributes::None }).unwrap();
}

fn activate(duel: &mut Duel, id: CardId) {
    let side = duel.active();
    let spot = Spot { side, zone: Zone::Hand(in_hand(duel, side, id)) };
    duel.play(Move::Activate { spot }).unwrap();
}

/// Answers with the set card in this place.
fn answer(duel: &mut Duel, side: Side, zone: usize) {
    duel.play(Move::Activate { spot: Spot { side, zone: Zone::Spell(zone) } }).unwrap();
}

fn target(duel: &mut Duel, spot: Spot) {
    duel.play(Move::Choose(Choice::Spot(spot))).unwrap();
}

fn prohibit(duel: &mut Duel, id: CardId) {
    activate(duel, PROHIBITION);
    duel.play(Move::Choose(Choice::Named(id))).unwrap();
}

/// What the player on turn can do with this card out of their hand.
fn plays(duel: &Duel, id: CardId) -> Vec<Move> {
    let place = in_hand(duel, duel.active(), id);
    let is_with_it = |a_move: &Move| match *a_move {
        Move::Summon { hand, .. } | Move::Set { hand, .. } | Move::SummonItself { hand, .. } => hand == place,
        Move::Activate { spot } => spot.zone == Zone::Hand(place),
        _ => false,
    };
    duel.legal_moves().iter().copied().filter(is_with_it).collect()
}

fn pass(duel: &mut Duel) {
    duel.play(Move::Pass).unwrap();
}

/// Goes to the next turn without doing anything.
fn next_turn(duel: &mut Duel) {
    let turn = duel.turn();
    while duel.turn() == turn {
        let moves = duel.legal_moves();
        let choice = [Move::EndTurn, Move::Pass].into_iter().find(|a_move| moves.contains(a_move));
        duel.play(choice.unwrap_or(moves[0])).unwrap();
    }
}

fn attack(duel: &mut Duel, zone: usize, target: Option<usize>) {
    if duel.phase() != Phase::Battle {
        duel.play(Move::BeginBattle).unwrap();
    }
    duel.play(Move::Attack { zone, target }).unwrap();
}

fn graveyard(duel: &Duel, side: Side) -> Vec<CardId> {
    duel[side].graveyard.iter().map(|card| card.id).collect()
}

#[test]
fn a_spell_goes_to_the_graveyard_after_its_effect() {
    let mut duel = duel([&[POT, HOLE], &[]]);
    summon(&mut duel, FILLER);
    activate(&mut duel, POT);
    assert_eq!((duel[Side::A].hand.len(), duel[Side::A].deck.len()), (6, 32));
    activate(&mut duel, HOLE);
    assert_eq!(graveyard(&duel, Side::A), [POT, FILLER, HOLE]);
}

#[test]
fn dark_hole_needs_a_monster() {
    let mut duel = duel([&[HOLE], &[]]);
    let hole = Move::Activate { spot: Spot { side: Side::A, zone: Zone::Hand(in_hand(&duel, Side::A, HOLE)) } };
    assert_eq!(duel.play(hole), Err(IllegalMove(hole)));
}

#[test]
fn mirror_force_answers_an_attack() {
    let mut duel = duel([&[MIRROR_FORCE], &[STRONG]]);
    set(&mut duel, MIRROR_FORCE);
    next_turn(&mut duel);
    summon(&mut duel, STRONG);
    attack(&mut duel, 0, None);
    assert_eq!(duel.question().map(|question| question.side), Some(Side::A));
    answer(&mut duel, Side::A, 0);
    assert_eq!((duel[Side::A].life, graveyard(&duel, Side::B)), (8000, vec![STRONG]));
}

#[test]
fn passing_lets_the_attack_through() {
    let mut duel = duel([&[MIRROR_FORCE], &[STRONG]]);
    set(&mut duel, MIRROR_FORCE);
    next_turn(&mut duel);
    summon(&mut duel, STRONG);
    attack(&mut duel, 0, None);
    pass(&mut duel);
    assert_eq!(duel[Side::A].life, 6200);
}

#[test]
fn trap_hole_can_be_negated() {
    let mut duel = duel([&[TRAP_HOLE], &[TOOLS, STRONG]]);
    set(&mut duel, TRAP_HOLE);
    next_turn(&mut duel);
    set(&mut duel, TOOLS);
    next_turn(&mut duel);
    next_turn(&mut duel);
    summon(&mut duel, STRONG);
    answer(&mut duel, Side::A, 0);
    answer(&mut duel, Side::B, 0);
    assert_eq!((duel[Side::B].life, duel[Side::B].occupied().count()), (7000, 1));
    assert_eq!(graveyard(&duel, Side::A), [TRAP_HOLE]);
}

#[test]
fn magic_jammer_costs_a_card() {
    let mut duel = duel([&[JAMMER], &[POT]]);
    set(&mut duel, JAMMER);
    next_turn(&mut duel);
    activate(&mut duel, POT);
    answer(&mut duel, Side::A, 0);
    duel.play(Move::Discard { hand: 0 }).unwrap();
    assert_eq!((duel[Side::A].hand.len(), duel[Side::B].hand.len()), (4, 5));
    assert_eq!(graveyard(&duel, Side::B), [POT]);
}

#[test]
fn equips_leave_with_their_monster() {
    let mut duel = duel([&[STRONG, SWORD, PENDANT, HOLE], &[]]);
    let monster = Spot { side: Side::A, zone: Zone::Monster(0) };
    summon(&mut duel, STRONG);
    activate(&mut duel, SWORD);
    target(&mut duel, monster);
    activate(&mut duel, PENDANT);
    target(&mut duel, monster);
    let stats = duel.stats(monster);
    assert_eq!((stats.attack, stats.defense), (2700, 800));
    activate(&mut duel, HOLE);
    assert_eq!(graveyard(&duel, Side::A), [STRONG, SWORD, HOLE, PENDANT]);
    assert_eq!(duel[Side::B].life, 7500);
}

#[test]
fn a_field_helps_its_monsters() {
    let mut duel = duel([&[STRONG, MOUNTAIN, TYPHOON], &[]]);
    let monster = Spot { side: Side::A, zone: Zone::Monster(0) };
    summon(&mut duel, STRONG);
    activate(&mut duel, MOUNTAIN);
    pass(&mut duel);
    assert_eq!(duel.stats(monster).attack, 2000);
    activate(&mut duel, TYPHOON);
    target(&mut duel, Spot { side: Side::A, zone: Zone::Field });
    assert_eq!(duel.stats(monster).attack, 1800);
}

#[test]
fn magician_of_faith_takes_a_spell_back() {
    let mut duel = duel([&[MAGICIAN, POT], &[]]);
    activate(&mut duel, POT);
    set(&mut duel, MAGICIAN);
    next_turn(&mut duel);
    next_turn(&mut duel);
    duel.play(Move::FlipSummon { zone: 0 }).unwrap();
    let pot = duel[Side::A].graveyard.iter().copied().find(|card| card.id == POT).unwrap();
    duel.play(Move::Choose(Choice::Card(pot))).unwrap();
    assert!(duel[Side::A].hand.contains(&pot) && !duel[Side::A].graveyard.contains(&pot));
}

#[test]
fn sangan_finds_a_weak_monster() {
    let mut duel = duel([&[SANGAN, HOLE], &[]]);
    summon(&mut duel, SANGAN);
    activate(&mut duel, HOLE);
    let Some(Question { ask: Ask::Card(found), .. }) = duel.question() else { panic!("no question") };
    let found = found[0];
    duel.play(Move::Choose(Choice::Card(found))).unwrap();
    assert!(duel[Side::A].hand.contains(&found));
}

#[test]
fn monster_reborn_takes_from_both_graveyards() {
    let mut duel = duel([&[TRAP_HOLE, REBORN], &[STRONG]]);
    set(&mut duel, TRAP_HOLE);
    next_turn(&mut duel);
    summon(&mut duel, STRONG);
    let strong = duel[Side::B].monsters[0].as_ref().unwrap().card;
    answer(&mut duel, Side::A, 0);
    next_turn(&mut duel);
    activate(&mut duel, REBORN);
    duel.play(Move::Choose(Choice::Card(strong))).unwrap();
    duel.play(Move::Choose(Choice::Position(Position::Attack))).unwrap();
    assert_eq!(duel[Side::A].monsters[0].as_ref().unwrap().card, strong);
}

#[test]
fn gravity_bind_stops_big_monsters() {
    let mut duel = duel([&[BIND], &[STRONG]]);
    set(&mut duel, BIND);
    next_turn(&mut duel);
    pass(&mut duel);
    summon(&mut duel, STRONG);
    assert!(duel.legal_moves().contains(&Move::BeginBattle));
    next_turn(&mut duel);
    answer(&mut duel, Side::A, 0);
    next_turn(&mut duel);
    assert!(!duel.legal_moves().contains(&Move::BeginBattle));
}

#[test]
fn a_named_card_cant_be_played() {
    let mut duel = duel([&[PROHIBITION, STRONG, POT, FILLER], &[POT, STRONG]]);
    prohibit(&mut duel, STRONG);
    assert!(plays(&duel, STRONG).is_empty());
    assert_eq!(plays(&duel, FILLER).len(), 2);
    assert_eq!(plays(&duel, POT).len(), 2);
    next_turn(&mut duel);
    assert!(plays(&duel, STRONG).is_empty());
}

#[test]
fn a_named_spell_cant_even_be_set() {
    let mut duel = duel([&[PROHIBITION, POT], &[]]);
    prohibit(&mut duel, POT);
    assert!(plays(&duel, POT).is_empty());
}

#[test]
fn naming_a_card_spares_those_that_are_out() {
    let mut duel = duel([&[STRONG, STRONG, PROHIBITION], &[POT, TYPHOON]]);
    summon(&mut duel, STRONG);
    set(&mut duel, PROHIBITION);
    next_turn(&mut duel);
    set(&mut duel, POT);
    next_turn(&mut duel);
    let own = |zone| Spot { side: Side::A, zone: Zone::Spell(zone) };
    duel.play(Move::Activate { spot: own(0) }).unwrap();
    duel.play(Move::Choose(Choice::Named(STRONG))).unwrap();
    assert!(plays(&duel, STRONG).is_empty());
    attack(&mut duel, 0, None);
    assert_eq!(duel[Side::B].life, 6200);
}

#[test]
fn a_named_card_is_free_again_when_prohibition_goes() {
    let mut duel = duel([&[PROHIBITION, TYPHOON, STRONG], &[]]);
    prohibit(&mut duel, STRONG);
    activate(&mut duel, TYPHOON);
    target(&mut duel, Spot { side: Side::A, zone: Zone::Spell(0) });
    assert_eq!(plays(&duel, STRONG).len(), 2);
}

#[test]
fn a_named_card_that_came_while_prohibition_was_negated_is_spared() {
    let mut duel = duel([&[PROHIBITION, STRONG, STRONG], &[ORDER]]);
    set(&mut duel, PROHIBITION);
    next_turn(&mut duel);
    set(&mut duel, ORDER);
    next_turn(&mut duel);
    while !duel.legal_moves().contains(&Move::EndTurn) {
        pass(&mut duel);
    }
    duel.play(Move::Activate { spot: Spot { side: Side::A, zone: Zone::Spell(0) } }).unwrap();
    duel.play(Move::Choose(Choice::Named(STRONG))).unwrap();
    answer(&mut duel, Side::B, 0);
    summon(&mut duel, STRONG);
    duel.play(Move::EndTurn).unwrap();
    while duel[Side::B].spells[0].is_some() {
        let moves = duel.legal_moves();
        let no = Move::Choose(Choice::No);
        duel.play(if moves.contains(&no) { no } else { Move::Pass }).unwrap();
    }
    next_turn(&mut duel);
    assert!(plays(&duel, STRONG).is_empty());
    attack(&mut duel, 0, None);
    assert_eq!(duel[Side::B].life, 6200);
}

#[test]
fn all_of_exodia_in_the_hand_wins() {
    let [head, left_arm, left_leg, right_arm, right_leg] = PIECES;
    let duel = duel([&[head, left_arm, left_leg, right_arm, right_leg], &[]]);
    assert_eq!(duel.outcome(), Some(Outcome::Won(Side::A)));
}

#[test]
fn a_part_of_exodia_isnt_enough() {
    let [head, left_arm, left_leg, right_arm, _] = PIECES;
    let duel = duel([&[head, left_arm, left_leg, right_arm, head], &[]]);
    assert_eq!(duel.outcome(), None);
}

#[test]
fn a_moth_grows_in_its_cocoon() {
    let own = [FILLER, FILLER, FILLER, PETIT_MOTH, COCOON, FILLER, FILLER, FILLER, SCARY_MOTH, GREAT_MOTH, GREATEST_MOTH];
    let mut duel = duel([&own, &[]]);
    summon(&mut duel, PETIT_MOTH);
    next_turn(&mut duel);
    next_turn(&mut duel);
    activate(&mut duel, COCOON);
    target(&mut duel, Spot::monster(Side::A, 0));
    for (moth, turn) in [(SCARY_MOTH, 6), (GREAT_MOTH, 10), (GREATEST_MOTH, 14)] {
        while duel.turn() < turn {
            if duel.active() == Side::A && duel[Side::A].hand.iter().any(|card| card.id == moth) {
                assert_eq!(plays(&duel, moth), []);
            }
            next_turn(&mut duel);
        }
        assert_eq!(plays(&duel, moth).len(), 2);
    }
}
