use crate::arriving::Arrival;
use crate::card::{Card, Kind, Race};
use crate::chain::Window;
use crate::duel::{Duel, Event, Phase, Position, Side, ZONES};
use crate::effect::{How, Moment, Use, EFFECT};
use crate::question::{Ask, Choice, Then};
use crate::rules::{Act, OwnSummon};
use crate::table::{Spot, Zone};
use std::fmt;

/// The monsters given up for a summon, in the order they were picked.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Tributes {
    None,
    One(Spot),
    Two(Spot, Spot),
    Three(Spot, Spot, Spot),
}

impl Tributes {
    pub fn spots(self) -> impl Iterator<Item = Spot> + Clone {
        let spots = match self {
            Tributes::None => [None; 3],
            Tributes::One(first) => [Some(first), None, None],
            Tributes::Two(first, second) => [Some(first), Some(second), None],
            Tributes::Three(first, second, third) => [Some(first), Some(second), Some(third)],
        };
        spots.into_iter().flatten()
    }

    fn and(self, spot: Spot) -> Option<Self> {
        match self {
            _ if self.spots().any(|picked| picked == spot) => None,
            Tributes::None => Some(Tributes::One(spot)),
            Tributes::One(first) => Some(Tributes::Two(first, spot)),
            Tributes::Two(first, second) => Some(Tributes::Three(first, second, spot)),
            Tributes::Three(..) => None,
        }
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
    /// a monster that comes out of the hand by its own rules
    SummonItself {
        hand: usize,
        tributes: Tributes,
        position: Position,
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
    /// an effect that's left for the end of the turn
    StartNow {
        card: Card,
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
    pub fn legal_moves(&self) -> &[Move] {
        self.legal_moves.get_or_init(|| self.find_moves())
    }

    fn find_moves(&self) -> Vec<Move> {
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
                Ask::Summon(summons) => summons.clone(),
                Ask::Discard => {
                    let is_cost = matches!(question.then, Then::Pay(_));
                    let hand = self[question.side].hand.iter().enumerate();
                    let hand = hand.filter(|(_, &card)| self.can_pick(question.side, card));
                    let fits = hand.filter(|(_, &card)| !is_cost || self.allows(Act::DiscardAsCost(card)));
                    fits.map(|(hand, _)| Move::Discard { hand }).collect()
                }
                Ask::Card(cards) => cards.iter().map(|&card| Move::Choose(Choice::Card(card))).collect(),
                Ask::Cards { cards, picked, can_stop } => {
                    let left = cards.iter().filter(|card| !picked.contains(card)).map(|&card| Move::Choose(Choice::Card(card)));
                    left.chain(can_stop.then_some(Move::Pass)).collect()
                }
                Ask::Tribute(spots) => spots.iter().map(|&spot| Move::Choose(Choice::Spot(spot))).collect(),
                Ask::Position(_, other) => [Position::Attack, *other].map(|p| Move::Choose(Choice::Position(p))).into(),
                Ask::YesOrNo(_) => [Choice::Yes, Choice::No].map(Move::Choose).into(),
                Ask::Player(_) => [question.side, question.side.other()].map(|side| Move::Choose(Choice::Player(side))).into(),
                Ask::Option(_, count) => (0..*count).map(|option| Move::Choose(Choice::Option(option))).collect(),
                Ask::NextBattle => [Choice::Yes, Choice::No, Choice::Back].map(Move::Choose).into(),
                Ask::Coin => [Choice::Heads, Choice::Tails].map(Move::Choose).into(),
                Ask::AnyCard => self.cards.ids().map(|id| Move::Choose(Choice::Named(id))).collect(),
                Ask::Race => Race::ALL.map(|race| Move::Choose(Choice::Race(race))).into(),
                Ask::Attribute(choices) => choices.iter().map(|&attribute| Move::Choose(Choice::Attribute(attribute))).collect(),
            },
        }
    }

    fn turn_moves(&self) -> Vec<Move> {
        let mut moves = Vec::new();
        let side = self.active;
        let hand = (0..self[side].hand.len()).map(Zone::Hand);
        let table = (0..ZONES).map(Zone::Monster).chain((0..ZONES).map(Zone::Spell)).chain([Zone::Field]);
        let is_locked = |card| self.locked_until.is_some() && !self.kind(card).is_monster();
        let can_use = |spot: &Spot| self.usable(side, *spot).is_some_and(|by| !is_locked(by.card));
        let usable = hand.chain(table).map(|zone| Spot { side, zone }).filter(can_use);
        moves.extend(usable.map(|spot| Move::Activate { spot }));
        let theirs = Spot { side: side.other(), zone: Zone::Field };
        if self.rules_at(theirs).is_some_and(|rules| rules.is_shared) && self.usable(side, theirs).is_some() {
            moves.push(Move::Activate { spot: theirs });
        }
        let left = self.later.iter().filter(|later| later.can_start_now && self.can_use(&later.by));
        moves.extend(left.map(|later| Move::StartNow { card: later.by.card }));
        if self.phase == Phase::Battle {
            for zone in (0..ZONES).filter(|&zone| self.can_declare_attack(Spot::monster(side, zone))) {
                let attacker = Spot::monster(side, zone);
                let targets = self.attackable(attacker).into_iter().filter_map(Spot::monster_zone);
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
            let can_set = self.spell_room(side, card).is_some() && self.can_play(side, card) && self.allows(Act::Play(card));
            if !self.kind(card).is_monster() && can_set && !is_locked(card) {
                moves.push(Move::Set { hand, tributes: Tributes::None });
            }
        }
        for (zone, monster) in self[side].occupied() {
            if !monster.position_locked && self.allows(Act::ChangePosition(Spot::monster(side, zone))) {
                if !monster.position.is_face_up() && self.allows(Act::NormalSummon(side)) {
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
        if !self[side].has_summoned {
            moves.extend(self.normal_summons(side));
        }
        for (hand, &card) in self[side].hand.iter().enumerate() {
            if !self.kind(card).is_monster() || !self.can_play(side, card) {
                continue;
            }
            let rules = self.rules(card);
            if let Some(own) =
                rules.summons_itself.filter(|_| self.allows(Act::SpecialSummon(side)) && self.allows(Act::SummonItself(card)))
            {
                let by = self.using_hand(side, card);
                if (own.can)(self, &by) {
                    let fits = |i: usize, spot| own.tributes[i](self, &by, spot);
                    let choices =
                        if own.pay.is_some() { vec![Tributes::None] } else { self.tribute_choices(side, own.tributes.len(), fits) };
                    moves.extend(choices.into_iter().flat_map(|tributes| {
                        [Position::Attack, Position::Defense].map(|position| Move::SummonItself { hand, tributes, position })
                    }));
                }
            }
        }
    }

    /// Summoning or setting monsters from the hand, whether or not their player did that already this turn.
    pub fn normal_summons(&self, side: Side) -> Vec<Move> {
        let mut moves = Vec::new();
        let can_summon = self.allows(Act::NormalSummon(side));
        let can_set = can_summon || self.allows(Act::FaceDown);
        let fits = |_, spot| self.allows(Act::TributeForSummon(spot));
        for (hand, &card) in self[side].hand.iter().enumerate() {
            let rules = self.rules(card);
            let Kind::Monster(stats) = self.kind(card) else { continue };
            if self.special_only(card).is_some() || !self.can_play(side, card) || !self.allows(Act::Play(card)) {
                continue;
            }
            for tributes in self.tribute_choices(side, stats.tributes_needed(), fits) {
                moves.extend(can_summon.then_some(Move::Summon { hand, tributes }));
                moves.extend(can_set.then_some(Move::Set { hand, tributes }));
            }
            let is_free = stats.tributes_needed() > 0 && rules.needs_no_tributes.is_some_and(|free| free(self, side));
            if is_free && can_summon && self.free_zone(side).is_some() {
                moves.push(Move::Summon { hand, tributes: Tributes::None });
            }
        }
        moves
    }

    fn using_hand(&self, side: Side, card: Card) -> Use {
        Use::new(card, side, None, &EFFECT)
    }

    /// Every way to give up so many monsters, as long as there's room for a new one then.
    fn tribute_choices(&self, side: Side, count: usize, fits: impl Fn(usize, Spot) -> bool) -> Vec<Tributes> {
        let mut choices = vec![Tributes::None];
        for i in 0..count {
            let spots: Vec<Spot> = self.possible_tributes(side).into_iter().filter(|&spot| fits(i, spot)).collect();
            choices = choices.iter().flat_map(|picked| spots.iter().filter_map(|&spot| picked.and(spot))).collect();
        }
        choices.retain(|tributes| self.zone_after(side, *tributes).is_some());
        choices
    }

    /// The new monster goes where the first tribute was, or into the first free zone.
    fn zone_after(&self, side: Side, tributes: Tributes) -> Option<usize> {
        let own = tributes.spots().find(|&spot| spot.side == side && self.allows(Act::UseZone(spot)));
        own.and_then(|spot| if let Zone::Monster(zone) = spot.zone { Some(zone) } else { None }).or(self.free_zone(side))
    }

    pub fn play(&mut self, chosen: Move) -> Result<(), IllegalMove> {
        if !self.legal_moves().contains(&chosen) {
            return Err(IllegalMove(chosen));
        }
        self.legal_moves.take();
        let side = self.active;
        if let Some(question) = self.question.take() {
            self.answer(question.side, question.then, chosen);
        } else {
            match chosen {
                Move::Summon { hand, tributes } => self.summon(hand, tributes, Position::Attack),
                Move::Set { hand, tributes } if self.kind(self[side].hand[hand]).is_monster() => self.summon(hand, tributes, Position::Set),
                Move::Set { hand, .. } => self.set_spell(side, hand),
                Move::SummonItself { hand, tributes, position } => self.summon_itself(hand, tributes, position),
                Move::FlipSummon { zone } => {
                    let spot = Spot::monster(side, zone);
                    let was_in_defense = self.monster(spot).is_some_and(|monster| !monster.position.is_attack());
                    self.turn_up(spot, Position::Attack);
                    if !self.allows(Act::FlipSummon(spot)) {
                        self.destroy(&[spot]);
                    } else {
                        self.arrive(Arrival { spot, how: How::Flip, was_in_defense });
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
                Move::EndBattle => self.leave_battle(),
                Move::EndTurn => self.begin_end_phase(),
                Move::Activate { spot } => self.use_card(side, spot),
                Move::StartNow { card } => self.start_now(card),
                Move::Discard { .. } | Move::Choose(_) | Move::Pass => {}
            }
            self[side].has_acted |= self.phase == Phase::Main1;
        }
        self.run();
        Ok(())
    }

    fn answer(&mut self, side: Side, then: Then, chosen: Move) {
        match (then, chosen) {
            (Then::Window | Then::Chain, Move::Activate { spot }) => self.use_card(side, spot),
            (Then::Window, _) => self.pass_window(if side == self.active { Window::First } else { Window::Second }),
            (Then::Pay(more), Move::Discard { hand }) => {
                self.discard_as_cost(side, hand);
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
            (Then::Option, Move::Choose(Choice::Option(option))) => self.pick_option(option),
            (Then::MoreTargets, Move::Choose(choice)) => self.pick_more_targets(choice == Choice::Yes),
            (Then::Go(then), Move::Choose(choice)) => then(self, choice),
            (Then::Go(then), Move::Pass) => then(self, Choice::No),
            (Then::Go(then), Move::Discard { hand }) => then(self, Choice::Spot(Spot { side, zone: Zone::Hand(hand) })),
            (Then::Summon, Move::Summon { hand, tributes }) => self.normal_summon(side, hand, tributes, Position::Attack),
            (Then::Summon, Move::Set { hand, tributes }) => self.normal_summon(side, hand, tributes, Position::Set),
            (Then::AttackTarget, Move::Choose(Choice::Spot(target))) => self.aim(Some(target)),
            (Then::AttackTarget, _) => self.give_up_attack(),
            _ => {}
        }
    }

    fn summon(&mut self, hand: usize, tributes: Tributes, position: Position) {
        let side = self.active;
        self[side].has_summoned = true;
        self.normal_summon(side, hand, tributes, position);
    }

    fn normal_summon(&mut self, side: Side, hand: usize, tributes: Tributes, position: Position) {
        self.pay_toll(side);
        self.summon_from_hand(side, hand, tributes, position, How::Normal);
    }

    fn summon_itself(&mut self, hand: usize, tributes: Tributes, position: Position) {
        let card = self[self.active].hand[hand];
        self.revivable.push(card);
        self.pay_toll(self.active);
        match self.rules(card).summons_itself {
            Some(OwnSummon { pay: Some(pay), .. }) => pay(self, &self.using_hand(self.active, card), position),
            Some(own) if own.is_unstoppable => self.summon_from_hand(self.active, hand, tributes, position, How::Special),
            _ => self.summon_from_hand(self.active, hand, tributes, position, How::Own),
        }
    }

    fn summon_from_hand(&mut self, side: Side, hand: usize, tributes: Tributes, position: Position, how: How) {
        let Some(zone) = self.zone_after(side, tributes) else { return };
        let card = self[side].hand.remove(hand);
        for spot in tributes.spots() {
            self.tribute(spot);
        }
        self.put_monster(Spot::monster(side, zone), card, position, how, false);
    }

    pub(crate) fn set_spell(&mut self, side: Side, hand: usize) {
        if let Some(spot) = self.lay_spell(side, hand, false) {
            self.events.extend(self.card_at(spot).map(|card| Event::Set { spot, card }));
            self.happened(Moment::Set(spot));
        }
    }

    pub(crate) fn lock_position(&mut self, spot: Spot) {
        if let Some(monster) = self.monster_mut(spot) {
            monster.position_locked = true;
        }
    }
}
