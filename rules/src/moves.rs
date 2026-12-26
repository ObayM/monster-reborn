use crate::card::{Kind, Race};
use crate::chain::Window;
use crate::duel::{Duel, Event, Phase, Position, Side, ZONES};
use crate::effect::{Act, How, Moment, On};
use crate::question::{Ask, Choice, Then};
use crate::table::{Leaving, Spot, Zone};
use std::fmt;

/// The zones of the monsters given up for a summon, in the order they were picked.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Tributes {
    None,
    One(usize),
    Two(usize, usize),
}

impl Tributes {
    pub fn zones(self) -> impl Iterator<Item = usize> {
        let (first, second) = match self {
            Tributes::None => (None, None),
            Tributes::One(zone) => (Some(zone), None),
            Tributes::Two(first, second) => (Some(first), Some(second)),
        };
        first.into_iter().chain(second)
    }
}

/// What a player can do. `hand` is a place in the hand, `zone` a monster zone.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Move {
    Summon {
        hand: usize,
        tributes: Tributes,
    },
    /// monsters, and spells and traps without tributes
    Set {
        hand: usize,
        tributes: Tributes,
    },
    FlipSummon {
        zone: usize,
    },
    ChangePosition {
        zone: usize,
    },
    BeginBattle,
    Attack {
        zone: usize,
        target: Option<usize>,
    },
    EndBattle,
    EndTurn,
    /// use a spell or trap
    Activate {
        spot: Spot,
    },
    Discard {
        hand: usize,
    },
    Choose(Choice),
    /// use nothing, or pick no target or nothing to attack after all
    Pass,
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct IllegalMove(pub Move);

impl fmt::Display for IllegalMove {
    fn fmt(&self, f: &mut fmt::Formatter) -> fmt::Result {
        write!(f, "{:?} is not allowed now", self.0)
    }
}

impl std::error::Error for IllegalMove {}

impl Duel {
    /// Everything that can be done now by the player who is asked, nothing when the duel is over.
    pub fn legal_moves(&self) -> Vec<Move> {
        if self.outcome.is_some() {
            return Vec::new();
        }
        match &self.question {
            None => self.turn_moves(),
            Some(question) => match &question.ask {
                Ask::Answer(spots) => spots.iter().map(|&spot| Move::Activate { spot }).chain([Move::Pass]).collect(),
                Ask::Target(choices) => {
                    let pass = matches!(question.then, Then::Target { can_pass: true }).then_some(Move::Pass);
                    choices.iter().map(|&choice| Move::Choose(choice)).chain(pass).collect()
                }
                Ask::AttackTarget(spots) => spots.iter().map(|&spot| Move::Choose(Choice::Spot(spot))).chain([Move::Pass]).collect(),
                Ask::Discard => (0..self[question.side].hand.len()).map(|hand| Move::Discard { hand }).collect(),
                Ask::Card(cards) => cards.iter().map(|&card| Move::Choose(Choice::Card(card))).collect(),
                Ask::Tribute(spots) => spots.iter().map(|&spot| Move::Choose(Choice::Spot(spot))).collect(),
                Ask::Position(_) => [Position::Attack, Position::Defense].map(|p| Move::Choose(Choice::Position(p))).into(),
                Ask::YesOrNo(_) => [Choice::Yes, Choice::No].map(Move::Choose).into(),
                Ask::Player(_) => [question.side, question.side.other()].map(|side| Move::Choose(Choice::Player(side))).into(),
                Ask::Option(_, count) => (0..*count).map(|option| Move::Choose(Choice::Option(option))).collect(),
                Ask::Coin => [Choice::Heads, Choice::Tails].map(Move::Choose).into(),
                Ask::Race => Race::ALL.map(|race| Move::Choose(Choice::Race(race))).into(),
            },
        }
    }

    fn turn_moves(&self) -> Vec<Move> {
        let mut moves = Vec::new();
        let side = self.active;
        let hand = (0..self[side].hand.len()).map(Zone::Hand);
        let table = (0..ZONES).map(Zone::Monster).chain((0..ZONES).map(Zone::Spell)).chain([Zone::Field]);
        let usable = hand.chain(table).map(|zone| Spot { side, zone }).filter(|&spot| self.usable(side, spot).is_some());
        moves.extend(usable.map(|spot| Move::Activate { spot }));
        if self.phase == Phase::Battle {
            for zone in (0..ZONES).filter(|&zone| self.can_declare_attack(Spot::monster(side, zone))) {
                let attacker = Spot::monster(side, zone);
                let targets = (0..ZONES).filter(|&target| self.can_be_attacked(Spot::monster(side.other(), target)));
                moves.extend(targets.map(|target| Move::Attack { zone, target: Some(target) }));
                if self.attacks_directly(attacker) {
                    moves.push(Move::Attack { zone, target: None });
                }
            }
            moves.push(Move::EndBattle);
            return moves;
        }
        self.add_summons(side, &mut moves);
        for (hand, &card) in self[side].hand.iter().enumerate() {
            if !self.kind(card).is_monster() && self.spell_room(side, card).is_some() {
                moves.push(Move::Set { hand, tributes: Tributes::None });
            }
        }
        for (zone, monster) in self[side].occupied() {
            if !monster.position_locked && self.allows(Act::ChangePosition(Spot::monster(side, zone))) {
                if !monster.position.is_face_up() {
                    moves.push(Move::FlipSummon { zone });
                }
                if monster.position != Position::Set {
                    moves.push(Move::ChangePosition { zone });
                }
            }
        }
        if self.can_battle(side) {
            moves.push(Move::BeginBattle);
        }
        moves.push(Move::EndTurn);
        moves
    }

    fn add_summons(&self, side: Side, moves: &mut Vec<Move>) {
        let player = &self[side];
        if player.has_summoned {
            return;
        }
        let tributes: Vec<usize> = (0..ZONES).filter(|&zone| self.can_tribute(Spot::monster(side, zone))).collect();
        for (hand, &card) in player.hand.iter().enumerate() {
            let Kind::Monster(stats) = self.kind(card) else { continue };
            let mut add = |tributes| moves.extend([Move::Summon { hand, tributes }, Move::Set { hand, tributes }]);
            match stats.tributes_needed() {
                0 if player.free_zone().is_some() => add(Tributes::None),
                0 => {}
                1 => tributes.iter().for_each(|&zone| add(Tributes::One(zone))),
                _ => {
                    for &first in &tributes {
                        for &second in tributes.iter().filter(|&&zone| zone != first) {
                            add(Tributes::Two(first, second));
                        }
                    }
                }
            }
        }
    }

    pub fn play(&mut self, chosen: Move) -> Result<(), IllegalMove> {
        if !self.legal_moves().contains(&chosen) {
            return Err(IllegalMove(chosen));
        }
        let side = self.active;
        if let Some(question) = self.question.take() {
            self.answer(question.side, question.then, chosen);
        } else {
            match chosen {
                Move::Summon { hand, tributes } => self.summon(hand, tributes, Position::Attack),
                Move::Set { hand, tributes } if self.kind(self[side].hand[hand]).is_monster() => self.summon(hand, tributes, Position::Set),
                Move::Set { hand, .. } => self.set_spell(hand),
                Move::FlipSummon { zone } => {
                    let spot = Spot::monster(side, zone);
                    let was_in_defense = self.monster(spot).is_some_and(|monster| !monster.position.is_attack());
                    self.turn_up(spot, Position::Attack);
                    self.lock_position(spot);
                    if let Some(card) = self.card_at(spot) {
                        self.happened(Moment::Summoned { spot, card, how: How::Flip });
                        if was_in_defense {
                            self.trigger(On::ToAttack, card, side, Some(spot));
                        }
                        self.start_flip_effect(card, spot);
                    }
                }
                Move::ChangePosition { zone } => {
                    self.lock_position(Spot::monster(side, zone));
                    self.change_position(Spot::monster(side, zone));
                }
                Move::BeginBattle => self.begin_battle(),
                Move::Attack { zone, target } => {
                    let target = target.map(|target| Spot::monster(side.other(), target));
                    self.attack(Spot::monster(side, zone), target);
                }
                Move::EndBattle => self.end_battle(),
                Move::EndTurn => self.begin_end_phase(),
                Move::Activate { spot } => self.use_card(side, spot),
                Move::Discard { .. } | Move::Choose(_) | Move::Pass => {}
            }
        }
        self.run();
        Ok(())
    }

    fn answer(&mut self, side: Side, then: Then, chosen: Move) {
        match (then, chosen) {
            (Then::Window | Then::Chain, Move::Activate { spot }) => self.use_card(side, spot),
            (Then::Window, _) => self.pass_window(if side == self.active { Window::First } else { Window::Second }),
            (Then::Pay(more), Move::Discard { hand }) => {
                self.discard(side, hand);
                if more > 0 {
                    self.ask(side, Ask::Discard, Then::Pay(more - 1));
                }
            }
            (Then::PayOffer(cost), Move::Choose(choice)) => self.answer_offer(choice == Choice::Yes, *cost),
            (Then::HandLimit, Move::Discard { hand }) => self.discard(side, hand),
            (Then::Pay(more), Move::Choose(Choice::Spot(spot))) => self.pay_tribute(spot, more),
            (Then::Target { .. }, Move::Choose(choice)) => self.target_picked(choice),
            (Then::Target { .. }, _) => self.offer_targets(),
            (Then::Player, Move::Choose(Choice::Player(player))) => self.chain[self.picking_for].by.player = player,
            (Then::Option, Move::Choose(Choice::Option(option))) => self.chain[self.picking_for].by.option = option,
            (Then::MoreTargets, Move::Choose(choice)) => self.pick_more_targets(choice == Choice::Yes),
            (Then::Go(then), Move::Choose(choice)) => then(self, choice),
            (Then::Go(then), Move::Discard { hand }) => then(self, Choice::Spot(Spot { side, zone: Zone::Hand(hand) })),
            (Then::AttackTarget, Move::Choose(Choice::Spot(target))) => self.aim(Some(target)),
            (Then::AttackTarget, _) => self.give_up_attack(),
            _ => {}
        }
    }

    /// The monster goes where the first tribute was, or into the first free zone.
    fn summon(&mut self, hand: usize, tributes: Tributes, position: Position) {
        let side = self.active;
        let Some(zone) = tributes.zones().next().or(self[side].free_zone()) else { return };
        let card = self[side].hand.remove(hand);
        for zone in tributes.zones() {
            self.together(|duel| duel.take_off_table(Spot::monster(side, zone), Leaving::Tributed, &[]));
        }
        self[side].has_summoned = true;
        self.put_monster(Spot::monster(side, zone), card, position, How::Normal);
    }

    fn set_spell(&mut self, hand: usize) {
        if let Some(spot) = self.lay_spell(self.active, hand, false) {
            self.events.extend(self.card_at(spot).map(|card| Event::Set { spot, card }));
            self.happened(Moment::Set(spot));
        }
    }

    fn lock_position(&mut self, spot: Spot) {
        if let Some(monster) = self.monster_mut(spot) {
            monster.position_locked = true;
        }
    }
}
