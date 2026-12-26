//! compare CARD_PROP.BIN CARD_NAMEENG.BIN RECORDING..: plays duels recorded from the original game (YGO_RECORD, see README.md) and
//! checks at every question that the table and everything that can be done are the same.

use rules::{
    Ask, Attribute, Card, CardId, CardInfo, CardTable, Choice as Picked, Deck, Duel, Event, Frame, How, Kind, Move, Outcome, Phase,
    Position, Race, Random, Side, Spell, Spot, Stats, Trap, Tributes, Zone,
};
use std::collections::{BTreeMap, BTreeSet};
use std::{env, fs, process};

type Result<T> = std::result::Result<T, String>;

fn main() {
    let mut args = env::args().skip(1);
    let mut file = || args.next().and_then(|path| fs::read(path).ok());
    let (Some(props), Some(names)) = (file(), file()) else {
        eprintln!("usage: compare CARD_PROP.BIN CARD_NAMEENG.BIN RECORDING..");
        process::exit(2)
    };
    let cards = card_table(&props, &names);
    let names: Vec<String> = names.as_chunks::<64>().0.iter().map(|name| read_name(name)).collect();
    let (mut duels, mut questions, mut different, mut unfinished) = (0, 0, 0, 0);
    let mut seen: BTreeMap<String, usize> = BTreeMap::new();
    for path in args {
        let text = String::from_utf8_lossy(&fs::read(&path).expect("recording")).into_owned();
        for (number, duel) in split_duels(&text).into_iter().enumerate() {
            duels += 1;
            match compare(&cards, &names, &duel, &mut questions, &mut seen) {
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

fn card_table(props: &[u8], names: &[u8]) -> CardTable {
    let cards = props.as_chunks::<4>().0.iter().zip(names.as_chunks::<64>().0);
    let info = cards.map(|(bytes, name)| CardInfo::new(&read_name(name), card_kind(u32::from_le_bytes(*bytes))));
    CardTable::new(info.collect())
}

fn read_name(name: &[u8]) -> String {
    name.iter().take_while(|&&byte| byte != 0).map(|&byte| byte as char).collect()
}

fn card_kind(p: u32) -> Kind {
    use Frame::*;
    let (icon, race) = (p >> 17 & 7, p >> 20 & 31);
    match race {
        21 => Kind::Trap(match icon {
            1 => Trap::Counter,
            4 => Trap::Lasting,
            _ => Trap::Normal,
        }),
        22 => Kind::Spell(match icon {
            2 => Spell::Field,
            3 => Spell::Equip,
            4 => Spell::Lasting,
            5 => Spell::Quick,
            6 => Spell::Ritual,
            _ => Spell::Normal,
        }),
        _ => Kind::Monster(Stats {
            frame: [Normal, Effect, Fusion, Ritual][(p >> 18 & 3) as usize],
            race: Race::ALL.get((race as usize).wrapping_sub(1)).copied().unwrap_or_default(),
            attribute: Attribute::ALL.get((p >> 29).wrapping_sub(1) as usize).copied().unwrap_or_default(),
            level: (p >> 25 & 15) as u8,
            attack: (p >> 9 & 0x1ff) as u16 * 10,
            defense: (p & 0x1ff) as u16 * 10,
        }),
    }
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
    chain: Vec<u16>,
    /// every shuffle until the next question, by serial
    shuffles: Vec<Vec<u8>>,
    /// coins, dice and random picks until then: out of how many, and which
    rolls: Vec<(usize, usize)>,
    /// the card that was named
    named: Option<CardId>,
}

impl Question {
    /// All the monsters by serial, in the order they lie on the table.
    fn monsters(&self) -> Vec<u8> {
        self.players.iter().flat_map(|player| player.monsters.iter().flatten()).map(|monster| monster.card.serial).collect()
    }
}

#[derive(Default)]
struct Table {
    life: u16,
    has_summoned: bool,
    hand: Vec<Card>,
    deck: Vec<Card>,
    graveyard: Vec<Card>,
    removed: Vec<Card>,
    fusions: Vec<Card>,
    monsters: Vec<Option<Monster>>,
    spells: Vec<Option<SpellOrTrap>>,
}

impl Table {
    fn parts(&self) -> [String; 8] {
        let cards = |what: &str, cards: &[Card]| {
            let cards: Vec<String> = cards.iter().map(|card| format!("{}:{}", card.serial, card.id)).collect();
            format!("{what} {}", cards.join(" "))
        };
        let monsters = self.monsters.iter().map(|monster| match monster {
            Some(m) => format!("{}:{} {:?} {}/{} locked: {}", m.card.serial, m.card.id, m.position, m.attack, m.defense, m.is_locked),
            None => "-".into(),
        });
        let spells = self.spells.iter().map(|spell| match spell {
            Some(s) => format!("{}:{} up: {} ready: {} in use: {}", s.card.serial, s.card.id, s.face_up, s.ready, s.in_use),
            None => "-".into(),
        });
        [
            format!("life {}, has summoned: {}", self.life, self.has_summoned),
            cards("hand", &self.hand),
            cards("graveyard", &self.graveyard),
            cards("removed", &self.removed),
            cards("fusions", &self.fusions),
            format!("monsters {}", monsters.collect::<Vec<_>>().join(", ")),
            format!("spells {}", spells.collect::<Vec<_>>().join(", ")),
            cards("deck", &self.deck),
        ]
    }
}

struct Monster {
    card: Card,
    position: Position,
    is_locked: bool,
    attack: u16,
    defense: u16,
}

struct SpellOrTrap {
    card: Card,
    face_up: bool,
    ready: bool,
    in_use: bool,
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
        let Some(question) = duel.questions.last_mut() else { continue };
        match tag {
            "C" => question.chain = words.iter().map(|word| read_card_id(word)).collect(),
            "S" => question.shuffles.push(words[2..].iter().map(|word| read_card(word).serial).collect()),
            "R" => {
                let (limit, value) = rest.split_once(':').unwrap();
                question.rolls.push((limit.parse().unwrap(), value.parse().unwrap()));
            }
            "N" => question.named = Some(number(0) as CardId),
            "P" => question.players.push(read_table(rest)),
            "O" => {
                question.kind = words[0].into();
                question.choices = words[1..].iter().map(|word| read_choice(word)).collect();
            }
            "T" => question.text = rest.into(),
            "A" => {
                question.answer = Some(read_choice(rest));
                // here any card with the number of a monster's zone stands for that monster
                if question.kind == "card" && ["Ancient Lamp", "As a replacement"].iter().any(|text| question.text.contains(text)) {
                    question.choices.iter_mut().chain(&mut question.answer).for_each(|choice| choice.2 = 0);
                }
            }
            _ => {}
        }
    }
    duels.iter_mut().for_each(only_last_picks);
    duels
}

/// In one list of the original a player can pick another card until they're done. Only the last one counts.
fn only_last_picks(duel: &mut Recorded) {
    let mut questions: Vec<Question> = Vec::new();
    for question in duel.questions.drain(..) {
        let is_same =
            question.text.starts_with("Select one card from the list") && question.choices.iter().any(|choice| choice.0 == "done");
        match questions.last_mut().filter(|_| is_same) {
            Some(first) => {
                first.answer = question.answer.filter(|answer| answer.0 == "pick").or(first.answer.take());
                first.shuffles.extend(question.shuffles);
                first.rolls.extend(question.rolls);
            }
            None => questions.push(question),
        }
    }
    duel.questions = questions;
}

fn read_choice(word: &str) -> Choice {
    let parts: Vec<&str> = word.split(':').collect();
    (parts[0].into(), parts[1].parse().unwrap(), parts[2].parse().unwrap(), parts[3].parse().unwrap())
}

fn read_card(word: &str) -> Card {
    let mut parts = word.split(':');
    let mut next = || parts.next().unwrap().parse::<u16>().unwrap();
    let serial = next() as u8;
    Card { serial, id: next(), owner: side(serial as usize & 1) }
}

fn read_card_id(word: &str) -> u16 {
    word.split(':').next().unwrap().parse().unwrap()
}

fn read_table(line: &str) -> Table {
    let parts: Vec<Vec<&str>> = line.split('|').map(|part| part.split_whitespace().collect()).collect();
    let cards = |i: usize| parts.get(i).into_iter().flatten().map(|word| read_card(word)).collect();
    let monster = |word: &&str| {
        if *word == "-" {
            return None;
        }
        let fields: Vec<&str> = word.split(':').collect();
        let position = match fields[2] {
            "2" => Position::Attack,
            "3" => Position::Defense,
            "1" => Position::Set,
            _ => Position::SetInAttack,
        };
        let is_locked = u32::from_str_radix(fields[3], 16).unwrap() >> 17 & 1 == 1;
        Some(Monster {
            card: read_card(word),
            position,
            is_locked,
            attack: fields[4].parse().unwrap(),
            defense: fields[5].parse().unwrap(),
        })
    };
    let spell = |word: &&str| {
        let fields: Vec<&str> = word.split(':').collect();
        let bits = |i: usize| u32::from_str_radix(fields[i], 16).unwrap();
        (*word != "-").then(|| SpellOrTrap {
            card: read_card(word),
            face_up: bits(2) & 2 != 0,
            ready: bits(2) & 0x400 != 0,
            in_use: bits(3) & 2 != 0,
        })
    };
    Table {
        life: parts[0][0].parse().unwrap(),
        has_summoned: u32::from_str_radix(parts[0][2], 16).unwrap() >> 17 & 1 == 1,
        hand: cards(1),
        deck: cards(2),
        graveyard: cards(3),
        removed: cards(6),
        fusions: cards(7),
        monsters: parts[4].iter().map(monster).collect(),
        spells: parts[5].iter().map(spell).collect(),
    }
}

fn table_of(duel: &Duel, number: usize) -> Table {
    let player = &duel[side(number)];
    let monsters = player.monsters.iter().enumerate().map(|(zone, monster)| {
        let stats = duel.stats(Spot::monster(side(number), zone));
        monster.as_ref().map(|m| Monster {
            card: m.card,
            position: m.position,
            is_locked: m.position_locked,
            attack: stats.attack,
            defense: stats.defense,
        })
    });
    let spells = player.spells.iter().chain([&player.field]);
    Table {
        life: player.life,
        has_summoned: player.has_summoned,
        hand: player.hand.clone(),
        deck: player.deck.iter().copied().collect(),
        graveyard: player.graveyard.clone(),
        removed: player.removed.clone(),
        fusions: player.fusions.clone(),
        monsters: monsters.collect(),
        spells: spells
            .map(|s| s.map(|s| SpellOrTrap { card: s.card, face_up: s.face_up, ready: s.ready, in_use: s.state.in_use }))
            .collect(),
    }
}

/// The original counts places through: monsters from 0, spells from 5, the field card 10, the hand 11.
fn read_spot(whose: usize, place: usize, number: usize) -> Spot {
    let zone = match place {
        0 => Zone::Monster(number),
        5 => Zone::Spell(number),
        10 => Zone::Field,
        11 => Zone::Hand(number),
        other => panic!("place {other}"),
    };
    Spot { side: side(whose), zone }
}

/// Where the player clicks to start what this card left for later: the deck or the graveyard.
fn pile_for(duel: &Duel, card: Card) -> usize {
    if duel.name(card) == "Last Will" {
        13
    } else {
        14
    }
}

fn write_spot(what: &str, spot: Spot) -> Choice {
    let (place, number) = match spot.zone {
        Zone::Monster(number) => (0, number),
        Zone::Spell(number) => (5, number),
        Zone::Field => (10, 0),
        Zone::Hand(number) => (11, number),
    };
    (what.into(), spot.side as usize, place, number)
}

/// The original asks for some moves in several steps: this is what was picked so far.
struct Picking {
    user: Side,
    verb: String,
    from: usize,
    picked: Vec<Spot>,
    /// first it asks whether to summon without tributes or to go past the monsters, if that is possible
    free: Option<Move>,
}

impl Picking {
    /// The next pick this move would need, if it begins with what was picked already.
    fn next_pick(&self, a_move: &Move) -> Option<Option<Spot>> {
        let (from, picks): (usize, Vec<Spot>) = match *a_move {
            Move::Summon { hand, tributes } if self.verb == "summon" => (hand, tributes.spots().collect()),
            Move::Set { hand, tributes } if self.verb == "set" => (hand, tributes.spots().collect()),
            Move::SummonItself { hand, tributes, position } if self.verb == special(position) => (hand, tributes.spots().collect()),
            Move::Attack { zone, target } if self.verb == "attack" => {
                (zone, target.into_iter().map(|target| Spot::monster(self.user.other(), target)).collect())
            }
            _ => return None,
        };
        (from == self.from && picks.starts_with(&self.picked)).then(|| picks.get(self.picked.len()).copied())
    }
}

/// What the menu calls a monster coming out by itself.
fn special(position: Position) -> &'static str {
    if position.is_attack() {
        "special-attack"
    } else {
        "special-defense"
    }
}

/// Whether the duel was played to its end, or what's different.
fn compare(
    cards: &CardTable,
    names: &[String],
    recorded: &Recorded,
    questions: &mut usize,
    seen: &mut BTreeMap<String, usize>,
) -> Result<bool> {
    let Some(first) = recorded.questions.first() else { return Ok(false) };
    let decks = [0, 1].map(|p| {
        let player = &first.players[p];
        Deck { main: player.hand.iter().chain(&player.deck).copied().collect(), fusions: player.fusions.clone() }
    });
    let mut duel = Duel::new(cards.clone(), decks, side(first.active), Random::new(0));
    let mut picking: Option<Picking> = None;
    // the original asks yes or no before a card can be picked
    let mut said_yes = false;

    for (place, question) in recorded.questions.iter().enumerate() {
        *questions += 1;
        let fail = |why: String| Err(format!("line {}, turn {}: {why}", question.line, question.turn));
        if let Some(why) = different_table(&duel, question) {
            return fail(why);
        }
        let moves = duel.legal_moves();
        let (offered, possible) = (offered(question), possible(&duel, moves, &picking, said_yes, question));
        if offered != possible {
            return fail(format!(
                "\"{}\" with {:?} picked\n  original {offered:?}\n  here     {possible:?}",
                question.text,
                picking.map(|p| (p.verb, p.picked))
            ));
        }
        let Some(answer) = &question.answer else { return Ok(false) };
        let chosen = match (question.kind.as_str(), answer.0.as_str()) {
            _ if duel.question().is_some() && !is_like_menu(&duel) => answer_to(&duel, answer, question.named, &mut said_yes),
            // when a card draws the attack to one monster, the original doesn't ask
            ("menu", "attack") if duel.drawn_to(read_spot(answer.1, answer.2, answer.3)).len() == 1 => {
                let target = duel.drawn_to(read_spot(answer.1, answer.2, answer.3))[0].monster_zone();
                Some(Move::Attack { zone: answer.3, target })
            }
            ("menu", verb) | ("card", verb @ ("summon" | "set")) => {
                let number = answer.3;
                let simple = match verb {
                    "summon" => Some(Move::Summon { hand: number, tributes: Tributes::None }),
                    "set" => Some(Move::Set { hand: number, tributes: Tributes::None }),
                    "special-attack" => Some(Move::SummonItself { hand: number, tributes: Tributes::None, position: Position::Attack }),
                    "special-defense" => Some(Move::SummonItself { hand: number, tributes: Tributes::None, position: Position::Defense }),
                    "flip" => Some(Move::FlipSummon { zone: number }),
                    "defense" | "offense" => Some(Move::ChangePosition { zone: number }),
                    "attack" => Some(Move::Attack { zone: number, target: None }),
                    "battle" => Some(Move::BeginBattle),
                    "main2" => Some(Move::EndBattle),
                    "end" => Some(Move::EndTurn),
                    // clicking on a deck or a graveyard
                    "activate" if answer.2 > 11 => {
                        moves.iter().copied().find(|a_move| matches!(a_move, Move::StartNow { card } if pile_for(&duel, *card) == answer.2))
                    }
                    "activate" => Some(Move::Activate { spot: read_spot(answer.1, answer.2, number) }),
                    _ => return fail(format!("unknown move {verb}")),
                };
                let simple = simple.filter(|a_move| moves.contains(a_move));
                let asks = Picking { user: duel.active(), verb: verb.into(), from: number, picked: Vec::new(), free: simple };
                if moves.iter().any(|a_move| asks.next_pick(a_move).flatten().is_some()) {
                    picking = Some(asks);
                    None
                } else {
                    simple
                }
            }
            ("dialog", "yes") => picking.as_mut().and_then(|picking| {
                picking.picked.clear();
                picking.free
            }),
            ("dialog", "no") => {
                // to the original's menu a summon that's called off is something they did
                let player = duel.active();
                duel[player].has_acted |= duel.phase() == Phase::Main1;
                picking = picking.filter(|picking| picking.free.is_some()).map(|picking| Picking { free: None, ..picking });
                None
            }
            ("card", "cancel") => {
                if picking.as_ref().is_some_and(|p| p.verb == "attack") {
                    picking = None;
                }
                None
            }
            ("card", _) => match &mut picking {
                None => return fail("a card picked for nothing".into()),
                Some(p) => {
                    p.picked.push(read_spot(answer.1, answer.2, answer.3));
                    moves.iter().copied().find(|a_move| p.next_pick(a_move) == Some(None))
                }
            },
            other => return fail(format!("unknown answer {other:?}")),
        };
        if let Some(chosen) = chosen {
            picking = None;
            said_yes = false;
            let then = recorded.questions.get(place + 1).map_or(Vec::new(), Question::monsters);
            duel.expect(question.shuffles.clone(), question.rolls.clone(), then);
            duel.play(chosen).map_err(|e| e.to_string())?;
            if duel.shuffles_expected() > 0 {
                return fail(format!("after {answer:?} the original shuffled {} times more", duel.shuffles_expected()));
            }
            count(names, &duel.take_events(), chosen, &duel, seen);
        }
    }

    let Some((outcome, life, turn)) = recorded.end else { return Ok(false) };
    let here = (duel.outcome(), [duel[Side::A].life, duel[Side::B].life], duel.turn());
    if here != (Some(outcome), life, turn) {
        return Err(format!("the end\n  original {:?}\n  here     {here:?}", (outcome, life, turn)));
    }
    Ok(true)
}

/// Whether this names a card neither player has.
fn is_unused(duel: &Duel, named: &Move) -> bool {
    let Move::Choose(Picked::Named(id)) = named else { return false };
    [0, 1].iter().all(|&player| {
        let Table { hand, deck, graveyard, removed, fusions, monsters, spells, .. } = table_of(duel, player);
        let monsters = monsters.iter().flatten().map(|monster| monster.card);
        let on_table = monsters.chain(spells.iter().flatten().map(|spell| spell.card));
        [hand, deck, graveyard, removed, fusions].concat().into_iter().chain(on_table).all(|card| card.id != *id)
    })
}

/// Some cards let their player do one of the things a turn's menu offers.
fn is_like_menu(duel: &Duel) -> bool {
    duel.question().is_some_and(|question| matches!(question.ask, Ask::Summon(_)))
}

/// The answer to a question of the duel, if the original doesn't still have to ask for the card.
fn answer_to(duel: &Duel, answer: &Choice, named: Option<CardId>, said_yes: &mut bool) -> Option<Move> {
    let (what, whose, place, number) = (answer.0.as_str(), answer.1, answer.2, answer.3);
    match (&duel.question()?.ask, what) {
        (Ask::Answer(_), "no") => Some(Move::Pass),
        (Ask::Answer(_), "activate") => Some(Move::Activate { spot: read_spot(whose, place, number) }),
        (Ask::Answer(_), _) => {
            *said_yes = what == "yes";
            None
        }
        (Ask::Target(choices), "cancel") if choices.contains(&Picked::No) => Some(Move::Choose(Picked::No)),
        (Ask::AttackTarget(_) | Ask::Target(_), "cancel") => Some(Move::Pass).filter(|pass| duel.legal_moves().contains(pass)),
        (Ask::Target(_) | Ask::AttackTarget(_), "card") => Some(Move::Choose(Picked::Spot(read_spot(whose, place, number)))),
        (Ask::Target(choices), "pick") => choices.get(number).map(|&choice| Move::Choose(choice)),
        (Ask::Tribute(_), "card") => Some(Move::Choose(Picked::Spot(read_spot(whose, place, number)))),
        (Ask::YesOrNo(_), "yes") => Some(Move::Choose(Picked::Yes)),
        (Ask::YesOrNo(_), "no") => Some(Move::Choose(Picked::No)),
        (Ask::Player(_), "button") => Some(Move::Choose(Picked::Player(side(whose ^ number)))),
        (Ask::Option(..), "button") => Some(Move::Choose(Picked::Option(number))),
        (Ask::NextBattle, "button") => [Picked::Yes, Picked::No, Picked::Back].get(number).map(|&choice| Move::Choose(choice)),
        // first which kind of card and maybe which kind of monster. In recordings that don't say which card, nobody has it
        (Ask::AnyCard, "button") if number == 0 && !*said_yes => {
            *said_yes = true;
            None
        }
        (Ask::AnyCard, "button") if named.is_some() => named.map(|id| Move::Choose(Picked::Named(id))),
        (Ask::AnyCard, "button") => duel.legal_moves().iter().copied().find(|a_move| is_unused(duel, a_move)),
        (Ask::Coin, "heads") => Some(Move::Choose(Picked::Heads)),
        (Ask::Coin, "tails") => Some(Move::Choose(Picked::Tails)),
        (Ask::Attribute(_), "attribute") => Some(Move::Choose(Picked::Attribute(Attribute::ALL[number]))),
        (Ask::Race, "type") => Some(Move::Choose(Picked::Race(Race::ALL[number]))),
        (Ask::Card(cards), "pick") => cards.get(number).map(|&card| Move::Choose(Picked::Card(card))),
        (Ask::Cards { cards, .. }, "pick") => cards.get(number).map(|&card| Move::Choose(Picked::Card(card))),
        (Ask::Cards { .. }, "done") => Some(Move::Pass),
        (Ask::Discard, "card") => Some(Move::Discard { hand: number }),
        (Ask::Position(..), "attack-position") => Some(Move::Choose(Picked::Position(Position::Attack))),
        (Ask::Position(_, other), _) => Some(Move::Choose(Picked::Position(*other))),
        _ => None,
    }
}

fn count(names: &[String], events: &[Event], played: Move, duel: &Duel, seen: &mut BTreeMap<String, usize>) {
    let mut add = |what: &str| *seen.entry(what.to_string()).or_default() += 1;
    let in_battle = matches!(played, Move::Attack { .. });
    for event in events {
        match event {
            Event::Summoned { how: How::Normal, .. } => add("summoned"),
            Event::Summoned { how: How::Special | How::Own, .. } => add("special summoned"),
            Event::Tributed { .. } => add("tributed"),
            Event::Set { .. } => add("set"),
            Event::TurnedUp { .. } => add("turned up"),
            Event::ChangedPosition { .. } => add("changed position"),
            Event::Destroyed { .. } => add(if in_battle { "destroyed in battle" } else { "destroyed" }),
            Event::Discarded { .. } => add("discarded"),
            Event::Attacked { target, .. } => add(if target.is_some() { "attacked a monster" } else { "attacked directly" }),
            Event::Used { card, .. } => add(&format!("used {}", names[card.id as usize])),
            Event::Negated { .. } => add("negated"),
            Event::Equipped { .. } => add("equipped"),
            Event::ToHand { .. } => add("back to the hand"),
            _ => {}
        }
    }
    add(match duel.question().map(|question| &question.ask) {
        Some(Ask::AttackTarget(_)) => "asked for a new target",
        Some(Ask::Answer(_)) if duel.chain().is_empty() => "asked in a window",
        Some(Ask::Answer(_)) => "asked in a chain",
        Some(Ask::Target(_)) => "asked for a target",
        Some(Ask::Card(_)) => "asked for a card",
        _ => "played on",
    });
    if duel.outcome().is_some() {
        let no_life = [Side::A, Side::B].iter().any(|&side| duel[side].life == 0);
        add(if no_life { "won by life points" } else { "won by empty deck" });
    }
}

fn different_table(duel: &Duel, question: &Question) -> Option<String> {
    let phase = match duel.phase() {
        Phase::Draw => 0,
        Phase::Standby => 1,
        Phase::Main1 => 2,
        Phase::Battle => 3,
        Phase::Main2 => 4,
        Phase::End => 5,
    };
    let here = (duel.turn(), duel.active() as usize, phase, duel.asked() as usize, duel.outcome());
    let there = (question.turn, question.active, question.phase, question.seat, None);
    if here != there {
        let ask = duel.question().map(|question| &question.ask);
        return Some(format!("turn, player, phase, who is asked, result\n  original {there:?}\n  here     {here:?} {ask:?}"));
    }
    let chain: Vec<u16> = duel.chain().iter().map(|link| link.by.card.id).collect();
    if chain != question.chain {
        return Some(format!("chain\n  original {:?}\n  here     {chain:?}", question.chain));
    }
    (0..2).find_map(|player| {
        let (here, there) = (table_of(duel, player).parts(), question.players[player].parts());
        let part = there.iter().zip(&here).find(|(there, here)| there != here);
        part.map(|(there, here)| format!("player {player}\n  original {there}\n  here     {here}"))
    })
}

fn offered(question: &Question) -> BTreeSet<Choice> {
    question.choices.iter().filter(|choice| choice.0 != "cancel").cloned().collect()
}

/// The same choices the original would offer, worked out from the legal moves.
fn possible(duel: &Duel, moves: &[Move], picking: &Option<Picking>, said_yes: bool, question: &Question) -> BTreeSet<Choice> {
    let me = question.seat;
    let choice = |verb: &str, whose, place, number| (verb.to_string(), whose, place, number);
    let mut possible = BTreeSet::new();
    if let Some(asked) = duel.question().filter(|_| !is_like_menu(duel)) {
        let spot = |spot| write_spot("card", spot);
        let card = |(number, card): (usize, &Card)| choice("pick", card.owner as usize, 0, number);
        match &asked.ask {
            Ask::Answer(spots) if said_yes => possible.extend(spots.iter().map(|&spot| write_spot("activate", spot))),
            Ask::Answer(_) => possible.extend([choice("no", me, 0, 0), choice("yes", me, 0, 1)]),
            Ask::Target(choices) => possible.extend(choices.iter().enumerate().filter_map(|(number, picked)| match picked {
                Picked::Card(picked) => Some(card((number, picked))),
                Picked::Spot(picked) => Some(spot(*picked)),
                _ => None,
            })),
            Ask::AttackTarget(spots) | Ask::Tribute(spots) => possible.extend(spots.iter().map(|&picked| spot(picked))),
            Ask::Summon(_) => {}
            Ask::Discard => possible.extend(moves.iter().filter_map(|a_move| match a_move {
                Move::Discard { hand } => Some(choice("card", me, 11, *hand)),
                _ => None,
            })),
            Ask::Card(cards) => possible.extend(cards.iter().enumerate().map(card)),
            Ask::Cards { cards, picked, can_stop } => {
                possible.extend(cards.iter().enumerate().filter(|(_, card)| !picked.contains(card)).map(card));
                possible.extend(can_stop.then(|| choice("done", me, 0, 0)));
            }
            Ask::YesOrNo(_) => possible.extend([choice("no", me, 0, 0), choice("yes", me, 0, 1)]),
            Ask::Player(_) => possible.extend([choice("button", me, 0, 0), choice("button", me, 0, 1)]),
            Ask::Option(_, count) => possible.extend((0..*count).map(|option| choice("button", me, 0, option))),
            Ask::AnyCard => possible.extend((0..3).map(|option| choice("button", me, 0, option))),
            Ask::NextBattle => possible.extend((0..3).map(|option| choice("button", me, 0, option))),
            Ask::Coin => possible.extend([choice("heads", me, 0, 0), choice("tails", me, 0, 1)]),
            Ask::Attribute(choices) => possible.extend(choices.iter().map(|&attribute| choice("attribute", me, 0, attribute as usize))),
            Ask::Race => possible.extend((0..Race::ALL.len()).map(|race| choice("type", me, 0, race))),
            Ask::Position(..) => possible.extend([choice("attack-position", me, 0, 0), choice("defense-positio", me, 0, 1)]),
        }
        return possible;
    }
    match (question.kind.as_str(), picking) {
        ("dialog", Some(p)) if p.verb != "attack" || p.free.is_some() => possible.extend([choice("no", me, 0, 0), choice("yes", me, 0, 1)]),
        ("card", Some(p)) if p.verb != "attack" || p.free.is_none() => {
            possible.extend(moves.iter().filter_map(|a_move| p.next_pick(a_move)?).map(|spot| write_spot("card", spot)));
        }
        ("menu", _) | ("card", None) => {
            for a_move in moves {
                possible.insert(match *a_move {
                    Move::Summon { hand, .. } => choice("summon", me, 11, hand),
                    Move::Set { hand, .. } => choice("set", me, 11, hand),
                    Move::SummonItself { hand, position, .. } => choice(special(position), me, 11, hand),
                    Move::FlipSummon { zone } => choice("flip", me, 0, zone),
                    Move::ChangePosition { zone } => {
                        let in_attack = question.players[me].monsters[zone].as_ref().is_some_and(|m| m.position.is_attack());
                        choice(if in_attack { "defense" } else { "offense" }, me, 0, zone)
                    }
                    Move::Attack { zone, .. } => choice("attack", me, 0, zone),
                    Move::BeginBattle => choice("battle", me, 0, 0),
                    Move::EndBattle => choice("main2", me, 0, 0),
                    Move::EndTurn => choice("end", me, 0, 0),
                    Move::Activate { spot } => write_spot("activate", spot),
                    Move::StartNow { card } => choice("activate", me, pile_for(duel, card), 0),
                    Move::Discard { .. } | Move::Choose(_) | Move::Pass => continue,
                });
            }
        }
        _ => {}
    }
    possible
}
