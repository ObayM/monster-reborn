//! compare CARD_PROP.BIN RECORDING..: plays duels recorded from the original game (YGO_RECORD, see README.md) and
//! checks at every question that the table and everything that can be done are the same.

use rules::{Card, CardTable, Duel, Event, Move, Outcome, Phase, Position, Side, Stats, Tributes};
use std::collections::{BTreeMap, BTreeSet};
use std::{env, fs, process};

type Result<T> = std::result::Result<T, String>;

fn main() {
    let mut args = env::args().skip(1);
    let props = args.next().and_then(|path| fs::read(path).ok()).unwrap_or_else(|| {
        eprintln!("usage: compare CARD_PROP.BIN RECORDING..");
        process::exit(2)
    });
    let cards = card_table(&props);
    let (mut duels, mut questions, mut different, mut unfinished) = (0, 0, 0, 0);
    let mut seen = BTreeMap::new();
    for path in args {
        let text = String::from_utf8_lossy(&fs::read(&path).expect("recording")).into_owned();
        for (number, duel) in split_duels(&text).into_iter().enumerate() {
            duels += 1;
            match compare(&cards, &duel, &mut questions, &mut seen) {
                Ok(true) => {}
                Ok(false) => unfinished += 1,
                Err(why) => {
                    different += 1;
                    println!("{path} duel {number}: {why}");
                }
            }
        }
    }
    println!("how often things happened: {seen:?}");
    println!("{duels} duels ({unfinished} not played to the end), {questions} questions, {different} duels different");
    process::exit((different > 0) as i32);
}

fn card_table(props: &[u8]) -> CardTable {
    let stats = |bytes: &[u8; 4]| {
        let p = u32::from_le_bytes(*bytes);
        Stats { level: (p >> 25 & 15) as u8, attack: (p >> 9 & 0x1ff) as u16 * 10, defense: (p & 0x1ff) as u16 * 10 }
    };
    CardTable::new(props.as_chunks().0.iter().map(stats).collect())
}

/// Something that could be clicked, or was: what, whose, the place and the number in it.
type Choice = (String, usize, usize, usize);

#[derive(Default)]
struct Question {
    line: usize,
    turn: u16,
    active: usize,
    phase: u8,
    seat: usize,
    players: Vec<Table>,
    kind: String,
    choices: Vec<Choice>,
    text: String,
    answer: Option<Choice>,
}

#[derive(Debug, Default, PartialEq)]
struct Table {
    life: u16,
    has_summoned: bool,
    hand: Vec<Card>,
    deck: Vec<Card>,
    graveyard: Vec<Card>,
    monsters: Vec<Option<(Card, Position, bool)>>,
}

#[derive(Default)]
struct Recorded {
    questions: Vec<Question>,
    end: Option<(Outcome, [u16; 2], u16)>,
}

fn side(number: usize) -> Side {
    [Side::A, Side::B][number]
}

fn split_duels(text: &str) -> Vec<Recorded> {
    let mut duels: Vec<Recorded> = Vec::new();
    for (line, content) in text.lines().enumerate() {
        let (tag, rest) = content.split_once(' ').unwrap_or((content, ""));
        let words: Vec<&str> = rest.split_whitespace().collect();
        let number = |i: usize| words[i].parse::<usize>().expect(content);
        if tag == "Q" {
            let turn = number(0) as u16;
            let continues = duels.last().is_some_and(|d| d.end.is_none() && d.questions.last().is_none_or(|q| q.turn <= turn));
            if !continues {
                duels.push(Recorded::default());
            }
            let question =
                Question { line: line + 1, turn, active: number(1), phase: number(2) as u8, seat: number(3), ..Question::default() };
            duels.last_mut().unwrap().questions.push(question);
            continue;
        }
        let Some(duel) = duels.last_mut() else { continue };
        if tag == "E" {
            let outcome = if number(0) == 2 { Outcome::Draw } else { Outcome::Won(side(number(0))) };
            duel.end = Some((outcome, [number(1) as u16, number(2) as u16], number(3) as u16));
            continue;
        }
        let question = duel.questions.last_mut().unwrap();
        match tag {
            "P" => question.players.push(read_table(rest)),
            "O" => {
                question.kind = words[0].into();
                question.choices = words[1..].iter().map(|word| read_choice(word)).collect();
            }
            "T" => question.text = rest.into(),
            "A" => question.answer = Some(read_choice(rest)),
            _ => {}
        }
    }
    duels
}

fn read_choice(word: &str) -> Choice {
    let parts: Vec<&str> = word.split(':').collect();
    (parts[0].into(), parts[1].parse().unwrap(), parts[2].parse().unwrap(), parts[3].parse().unwrap())
}

fn read_card(word: &str) -> Card {
    let mut parts = word.split(':');
    let mut next = || parts.next().unwrap().parse::<u16>().unwrap();
    Card { serial: next() as u8, id: next() }
}

fn read_table(line: &str) -> Table {
    let parts: Vec<Vec<&str>> = line.split('|').map(|part| part.split_whitespace().collect()).collect();
    let cards = |i: usize| parts[i].iter().map(|word| read_card(word)).collect();
    let monster = |word: &&str| {
        if *word == "-" {
            return None;
        }
        let fields: Vec<&str> = word.split(':').collect();
        let position = match fields[2] {
            "2" => Position::Attack,
            "3" => Position::Defense,
            "1" => Position::Set,
            other => panic!("position {other}"),
        };
        Some((read_card(word), position, u32::from_str_radix(fields[3], 16).unwrap() >> 17 & 1 == 1))
    };
    Table {
        life: parts[0][0].parse().unwrap(),
        has_summoned: u32::from_str_radix(parts[0][2], 16).unwrap() >> 17 & 1 == 1,
        hand: cards(1),
        deck: cards(2),
        graveyard: cards(3),
        monsters: parts[4].iter().map(monster).collect(),
    }
}

fn table_of(duel: &Duel, number: usize) -> Table {
    let player = &duel[side(number)];
    Table {
        life: player.life,
        has_summoned: player.has_summoned,
        hand: player.hand.clone(),
        deck: player.deck.iter().copied().collect(),
        graveyard: player.graveyard.clone(),
        monsters: player.monsters.iter().map(|m| m.map(|m| (m.card, m.position, m.position_locked))).collect(),
    }
}

/// The original asks for some moves in several steps: this is what was picked so far.
struct Picking {
    verb: String,
    from: usize,
    picked: Vec<usize>,
}

impl Picking {
    /// The next pick this move would need, if it begins with what was picked already.
    fn next_pick(&self, a_move: &Move) -> Option<Option<usize>> {
        let (from, picks): (usize, Vec<usize>) = match *a_move {
            Move::Summon { hand, tributes } if self.verb == "summon" => (hand, tributes.zones().collect()),
            Move::Set { hand, tributes } if self.verb == "set" => (hand, tributes.zones().collect()),
            Move::Attack { zone, target } if self.verb == "attack" => (zone, target.into_iter().collect()),
            _ => return None,
        };
        (from == self.from && picks.starts_with(&self.picked)).then(|| picks.get(self.picked.len()).copied())
    }
}

/// Whether the duel was played to its end, or what's different.
fn compare(cards: &CardTable, recorded: &Recorded, questions: &mut usize, seen: &mut BTreeMap<&str, usize>) -> Result<bool> {
    let Some(first) = recorded.questions.first() else { return Ok(false) };
    let decks = [0, 1].map(|p| first.players[p].hand.iter().chain(&first.players[p].deck).copied().collect());
    let mut duel = Duel::new(cards.clone(), decks, side(first.active));
    let mut picking: Option<Picking> = None;

    for question in &recorded.questions {
        *questions += 1;
        let fail = |why: String| Err(format!("line {}, turn {}: {why}", question.line, question.turn));
        if let Some(why) = different_table(&duel, question) {
            return fail(why);
        }
        let moves = duel.legal_moves();
        let (offered, possible) = (offered(question), possible(&moves, &picking, question));
        if offered != possible {
            return fail(format!(
                "\"{}\" with {:?} picked\n  original {offered:?}\n  here     {possible:?}",
                question.text,
                picking.map(|p| (p.verb, p.picked))
            ));
        }
        let Some(answer) = &question.answer else { return Ok(false) };
        let chosen = match (question.kind.as_str(), answer.0.as_str()) {
            ("menu", verb) => {
                let number = answer.3;
                let simple = match verb {
                    "summon" => Some(Move::Summon { hand: number, tributes: Tributes::None }),
                    "set" => Some(Move::Set { hand: number, tributes: Tributes::None }),
                    "flip" => Some(Move::FlipSummon { zone: number }),
                    "defense" | "offense" => Some(Move::ChangePosition { zone: number }),
                    "attack" => Some(Move::Attack { zone: number, target: None }),
                    "battle" => Some(Move::BeginBattle),
                    "main2" => Some(Move::EndBattle),
                    "end" => Some(Move::EndTurn),
                    _ => return fail(format!("unknown move {verb}")),
                };
                simple.filter(|a_move| moves.contains(a_move)).or_else(|| {
                    picking = Some(Picking { verb: verb.into(), from: number, picked: Vec::new() });
                    None
                })
            }
            ("dialog", "yes") => {
                if let Some(picking) = &mut picking {
                    picking.picked.clear();
                }
                None
            }
            ("dialog", "no") => {
                picking = None;
                None
            }
            ("card", "cancel") => {
                if picking.as_ref().is_some_and(|p| p.verb == "attack") {
                    picking = None;
                }
                None
            }
            ("card", _) => match &mut picking {
                None => Some(Move::Discard { hand: answer.3 }),
                Some(p) => {
                    p.picked.push(answer.3);
                    moves.iter().copied().find(|a_move| p.next_pick(a_move) == Some(None))
                }
            },
            other => return fail(format!("unknown answer {other:?}")),
        };
        if let Some(chosen) = chosen {
            picking = None;
            duel.play(chosen).map_err(|e| e.to_string())?;
            count(&duel.take_events(), chosen, &duel, seen);
        }
    }

    let Some((outcome, life, turn)) = recorded.end else { return Ok(false) };
    let here = (duel.outcome(), [duel[Side::A].life, duel[Side::B].life], duel.turn());
    if here != (Some(outcome), life, turn) {
        return Err(format!("the end\n  original {:?}\n  here     {here:?}", (outcome, life, turn)));
    }
    Ok(true)
}

fn count(events: &[Event], played: Move, duel: &Duel, seen: &mut BTreeMap<&str, usize>) {
    let mut add = |what| *seen.entry(what).or_default() += 1;
    let destroyed = events.iter().filter(|e| matches!(e, Event::Destroyed { .. })).count();
    let flipped = events.iter().any(|e| matches!(e, Event::TurnedUp { .. }));
    let hurt = events.iter().find_map(|e| if let Event::LostLife { side, .. } = e { Some(*side == duel.active()) } else { None });
    match played {
        Move::Summon { tributes: Tributes::None, .. } => add("summon"),
        Move::Summon { tributes: Tributes::One(_), .. } => add("summon for one"),
        Move::Summon { .. } => add("summon for two"),
        Move::Set { tributes: Tributes::None, .. } => add("set"),
        Move::Set { tributes: Tributes::One(_), .. } => add("set for one"),
        Move::Set { .. } => add("set for two"),
        Move::FlipSummon { .. } => add("flip summon"),
        Move::ChangePosition { .. } => add("change position"),
        Move::Discard { .. } => add("discard"),
        Move::Attack { target: None, .. } => add("attack directly"),
        Move::Attack { .. } => {
            add(if flipped { "attack a set one" } else { "attack an open one" });
            add(["  nobody destroyed", "  one destroyed", "  both destroyed"][destroyed]);
            add(match hurt {
                None => "  nobody hurt",
                Some(true) => "  attacker hurt",
                Some(false) => "  defender hurt",
            });
        }
        _ => {}
    }
    if duel.outcome().is_some() {
        let no_life = [Side::A, Side::B].iter().any(|&side| duel[side].life == 0);
        add(if no_life { "won by life points" } else { "won by empty deck" });
    }
}

fn different_table(duel: &Duel, question: &Question) -> Option<String> {
    let phase = match duel.phase() {
        Phase::Main1 => 2,
        Phase::Battle => 3,
        Phase::Main2 => 4,
        Phase::End => 5,
    };
    let here = (duel.turn(), duel.active() as usize, phase, duel.active() as usize, duel.outcome());
    let there = (question.turn, question.active, question.phase, question.seat, None);
    if here != there {
        return Some(format!("turn, player, phase, who is asked, result\n  original {there:?}\n  here     {here:?}"));
    }
    (0..2).find_map(|player| {
        let (here, there) = (table_of(duel, player), &question.players[player]);
        (here != *there).then(|| format!("player {player}\n  original {there:?}\n  here     {here:?}"))
    })
}

fn offered(question: &Question) -> BTreeSet<Choice> {
    question.choices.iter().filter(|choice| choice.0 != "cancel").cloned().collect()
}

/// The same choices the original would offer, worked out from the legal moves.
fn possible(moves: &[Move], picking: &Option<Picking>, question: &Question) -> BTreeSet<Choice> {
    let me = question.seat;
    let choice = |verb: &str, whose, place, number| (verb.to_string(), whose, place, number);
    let mut possible = BTreeSet::new();
    match (question.kind.as_str(), picking) {
        ("dialog", Some(p)) if p.verb != "attack" => possible.extend([choice("no", me, 0, 0), choice("yes", me, 0, 1)]),
        ("card", Some(p)) => {
            let whose = if p.verb == "attack" { 1 - me } else { me };
            possible.extend(moves.iter().filter_map(|a_move| p.next_pick(a_move)?).map(|zone| choice("card", whose, 0, zone)));
        }
        ("menu", _) => {
            for a_move in moves {
                possible.insert(match *a_move {
                    Move::Summon { hand, .. } => choice("summon", me, 11, hand),
                    Move::Set { hand, .. } => choice("set", me, 11, hand),
                    Move::FlipSummon { zone } => choice("flip", me, 0, zone),
                    Move::ChangePosition { zone } => {
                        let in_attack = question.players[me].monsters[zone].is_some_and(|m| m.1 == Position::Attack);
                        choice(if in_attack { "defense" } else { "offense" }, me, 0, zone)
                    }
                    Move::Attack { zone, .. } => choice("attack", me, 0, zone),
                    Move::BeginBattle => choice("battle", me, 0, 0),
                    Move::EndBattle => choice("main2", me, 0, 0),
                    Move::EndTurn => choice("end", me, 0, 0),
                    Move::Discard { .. } => continue,
                });
            }
        }
        ("card", None) => possible.extend(moves.iter().filter_map(|a_move| match *a_move {
            Move::Discard { hand } => Some(choice("card", me, 11, hand)),
            _ => None,
        })),
        _ => {}
    }
    possible
}
