use crate::battle::FightStep;
use crate::card::Kind;
use crate::chain::Window;
use crate::duel::{Duel, Event, Outcome, Phase, Side, HAND_LIMIT};
use crate::duties::{DutyPlace, UPKEEP};
use crate::effect::Moment;
use crate::question::{Ask, Then};
use crate::rules::Act;
use crate::table::{Spot, Zone};

/// What comes next in the turn once everything else is done.
#[derive(Clone)]
pub(crate) enum Step {
    Draw,
    EndDraw,
    BeginStandby,
    /// what cards do in the standby phase, at the end of the battle or in the end phase: the place in the order of the one that was last
    Duties(Option<DutyPlace>),
    Fight(FightStep),
    EndBattle,
    HandLimit,
}

/// What a player goes without the next time it comes.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Skip {
    Draw,
    /// upkeep too, but cards still count their turns
    Standby,
    /// everything but what counts turns
    Turn,
}

/// The duties after this one only count turns, and come even in a standby phase that's skipped.
const LAST_SKIPPED: DutyPlace = (199, usize::MAX);

impl Duel {
    /// Goes on until somebody has to decide something or the duel is over.
    pub(crate) fn run(&mut self) {
        while self.question.is_none() && !self.is_won() {
            if let Some(step) = self.chain_step {
                self.run_chain(step);
            } else if !self.waiting.is_empty() {
                self.begin_chain();
            } else if let Some(window) = self.open_window() {
                self.ask_window(window);
            } else if let Some(arrival) = self.arriving.take() {
                self.has_arrived(arrival);
            } else {
                self.settle();
                if self.open_window().is_some() || !self.waiting.is_empty() {
                    continue;
                }
                match self.step.take() {
                    Some(step) => self.run_step(step),
                    None => return,
                }
            }
        }
    }

    fn open_window(&self) -> Option<Window> {
        self.window.filter(|_| self.put_off.is_empty())
    }

    fn run_step(&mut self, step: Step) {
        match step {
            Step::Draw => {
                self.locked_until = self.locked_until.filter(|&(side, turn)| side != self.active || turn > self.turn);
                self.draw_cards(self.active, 1);
                self.step = Some(Step::EndDraw);
            }
            Step::EndDraw => {
                self.happened(Moment::DrawPhaseOver);
                self.step = Some(Step::BeginStandby);
            }
            Step::BeginStandby => {
                self.begin_phase(Phase::Standby);
                let is_skipped = self.take_skip(Skip::Standby) || self.is_turn_skipped;
                self.step = Some(Step::Duties(is_skipped.then_some(LAST_SKIPPED)));
            }
            Step::Duties(last) => match self.next_duty(self.phase, last) {
                next if !self.put_off.is_empty() && next.as_ref().is_none_or(|((order, _), ..)| *order >= UPKEEP) => {
                    self.step = Some(Step::Duties(Some((UPKEEP - 1, usize::MAX))));
                    self.do_what_was_put_off(Vec::new());
                }
                Some((place, by, duty)) => {
                    self.step = Some(Step::Duties(Some(place)));
                    if let Some(done) = self.later.iter().position(|later| later.order == place && later.is_due(self.phase)) {
                        self.later.remove(done);
                    }
                    self.duty_of = Some(by.user);
                    let (events, put_off, earlier) = (self.events.len(), self.put_off.len(), self.moments.clone());
                    (duty.run)(self, &by);
                    self.duty_of = None;
                    let has_done_something = self.events.len() > events || self.question.is_some() || !self.waiting.is_empty();
                    if has_done_something && self.put_off.len() == put_off {
                        let last = if self.moments == earlier { Vec::new() } else { self.moments.clone() };
                        self.do_what_was_put_off(last);
                    }
                }
                None if self.phase == Phase::Battle => self.after_battle(),
                None if self.phase == Phase::Standby && !self.is_turn_skipped => self.begin_phase(Phase::Main1),
                None if self.phase == Phase::Standby => self.begin_end_phase(),
                None if self.is_turn_skipped => self.finish_turn(),
                None => self.step = Some(Step::HandLimit),
            },
            Step::Fight(step) => self.run_fight(step),
            Step::EndBattle => {
                self.happened(Moment::BattleEnds);
                self.step = Some(Step::Duties(None));
            }
            Step::HandLimit => {
                let no_limit = self.working_with(|rules| rules.no_hand_limit.then_some(())).next().is_some();
                if self[self.active].hand.len() > HAND_LIMIT && !no_limit {
                    self.step = Some(Step::HandLimit);
                    self.ask(self.active, Ask::Discard, Then::HandLimit);
                } else {
                    self.finish_turn();
                }
            }
        }
    }

    /// Whoever had to draw from an empty deck loses, or whose opponent has cards that win, or who has no life points, in this order.
    fn is_won(&mut self) -> bool {
        if self.outcome.is_none() {
            let sides = [Side::A, Side::B];
            let wins = |spot: Spot| self.rules_at(spot).and_then(|rules| rules.wins).is_some_and(|wins| wins(self, spot));
            let in_hand = |side: Side| (0..self[side].hand.len()).any(|hand| wins(Spot { side, zone: Zone::Hand(hand) }));
            let on_table = |side: Side| self.working_with(|rules| rules.wins).any(|(spot, wins)| spot.side == side && wins(self, spot));
            let ways = [
                sides.map(|side| self[side].out_of_cards),
                sides.map(|side| in_hand(side.other())),
                sides.map(|side| on_table(side.other())),
                sides.map(|side| self[side].life == 0),
            ];
            self.outcome = match ways.into_iter().find(|lost| lost.contains(&true)) {
                None => None,
                Some([true, true]) => Some(Outcome::Draw),
                Some([a_lost, _]) => Some(Outcome::Won(if a_lost { Side::B } else { Side::A })),
            };
            self.events.extend(self.outcome.map(Event::Ended));
        }
        self.outcome.is_some()
    }

    pub(crate) fn begin_turn(&mut self) {
        let (side, turn) = (self.active, self.turn);
        self.events.push(Event::TurnBegan { side, turn });
        self.begin_phase(Phase::Draw);
        self.is_turn_skipped = self.take_skip(Skip::Turn);
        let is_skipped = self.take_skip(Skip::Draw) || self.is_turn_skipped;
        self.step = Some(if is_skipped { Step::BeginStandby } else { Step::Draw });
    }

    /// Nobody can use or set spells and traps by themselves until this player's next draw phase.
    pub fn lock_spells(&mut self, until: Side) {
        self.locked_until = Some((until, self.turn + if until == self.active { 2 } else { 1 }));
    }

    pub fn is_turn_skipped(&self) -> bool {
        self.is_turn_skipped
    }

    pub fn skip_next(&mut self, side: Side, what: Skip) {
        self[side].skips.push(what);
    }

    /// Whether the turn player goes without that this time.
    fn take_skip(&mut self, what: Skip) -> bool {
        let skips = &mut self.players[self.active].skips;
        let count = skips.len();
        skips.retain(|&skip| skip != what);
        skips.len() < count
    }

    pub(crate) fn begin_phase(&mut self, phase: Phase) {
        self.phase = phase;
        self.events.push(Event::PhaseBegan(phase));
    }

    /// The turn ends by itself, unless there are too many cards in the hand.
    pub(crate) fn begin_end_phase(&mut self) {
        self.begin_phase(Phase::End);
        if !self.is_turn_skipped {
            self.happened(Moment::EndPhase);
        }
        self.step = Some(Step::Duties(None));
    }

    fn finish_turn(&mut self) {
        let next = self.active.other();
        let are_spells_ready = [Side::A, Side::B].map(|side| side == next || self.allows(Act::UseAtOnce));
        for (player, are_spells_ready) in self.players.iter_mut().zip(are_spells_ready) {
            player.has_summoned = false;
            player.has_acted = false;
            player.fallen.clear();
            player.lost.clear();
            player.got_monster = false;
            player.lost_monster = false;
            for monster in player.monsters.iter_mut().flatten() {
                monster.position_locked = false;
                monster.has_attacked = false;
                monster.was_summoned_now = false;
                monster.state.was_used = false;
                monster.state.has_fought = false;
            }
            for spell in player.spells.iter_mut().chain([&mut player.field]).flatten() {
                let kind = self.cards.info(spell.card.id).kind;
                let is_ready = !kind.is_monster() && (are_spells_ready || matches!(kind, Kind::Trap(_)));
                spell.ready |= !spell.face_up && is_ready;
                spell.state.was_used = false;
            }
        }
        self.count_down_marks();
        self.is_reversed = false;
        self.negated_today.clear();
        self.lost_monsters.clear();
        self.later.retain_mut(|later| later.turns.checked_sub(1).map(|left| later.turns = left).is_some());
        self.active = next;
        self.turn += 1;
        self.begin_turn();
    }
}
