use crate::battle::Fight;
use crate::duel::{Duel, Event, Outcome, Phase, Side, HAND_LIMIT};
use crate::effect::Moment;
use crate::question::{Ask, Then};

/// What comes next in the turn once everything else is done.
#[derive(Clone)]
pub(crate) enum Step {
    Draw,
    MainPhase,
    Fight(Fight),
    FinishFight(Fight),
    HandLimit,
}

impl Duel {
    /// Goes on until somebody has to decide something or the duel is over.
    pub(crate) fn run(&mut self) {
        while self.question.is_none() && !self.is_won() {
            if let Some(step) = self.chain_step {
                self.run_chain(step);
            } else if !self.waiting.is_empty() {
                self.begin_chain();
            } else if let Some(window) = self.window {
                self.ask_window(window);
            } else {
                self.settle();
                match self.step.take() {
                    Some(step) => self.run_step(step),
                    None => return,
                }
            }
        }
    }

    fn run_step(&mut self, step: Step) {
        match step {
            Step::Draw => {
                self.draw(self.active);
                self.happened(Moment::DrawPhaseOver);
                self.step = Some(Step::MainPhase);
            }
            Step::MainPhase => self.begin_phase(Phase::Main1),
            Step::Fight(fight) => self.fight(fight),
            Step::FinishFight(fight) => self.finish_fight(fight),
            Step::HandLimit => {
                if self[self.active].hand.len() > HAND_LIMIT {
                    self.step = Some(Step::HandLimit);
                    self.ask(self.active, Ask::Discard, Then::HandLimit);
                } else {
                    self.finish_turn();
                }
            }
        }
    }

    /// Equips that don't fit any more go, and hands with a card everybody saw are shuffled.
    pub(crate) fn settle(&mut self) {
        for side in [self.active, self.active.other()] {
            let player = &mut self.players[side as usize];
            if std::mem::take(&mut player.shuffle_hand) {
                self.random.shuffle_cards(&mut player.hand);
            }
        }
        self.settle_equips();
    }

    /// Whoever has no life points or had to draw from an empty deck loses.
    fn is_won(&mut self) -> bool {
        if self.outcome.is_none() {
            let lost = [Side::A, Side::B].map(|side| self[side].life == 0 || self[side].out_of_cards);
            self.outcome = match lost {
                [false, false] => None,
                [true, true] => Some(Outcome::Draw),
                [a_lost, _] => Some(Outcome::Won(if a_lost { Side::B } else { Side::A })),
            };
            self.events.extend(self.outcome.map(Event::Ended));
        }
        self.outcome.is_some()
    }

    pub(crate) fn begin_turn(&mut self) {
        let (side, turn) = (self.active, self.turn);
        self.events.push(Event::TurnBegan { side, turn });
        self.begin_phase(Phase::Draw);
        self.step = Some(Step::Draw);
    }

    pub(crate) fn begin_phase(&mut self, phase: Phase) {
        self.phase = phase;
        self.events.push(Event::PhaseBegan(phase));
    }

    /// The turn ends by itself, unless there are too many cards in the hand.
    pub(crate) fn begin_end_phase(&mut self) {
        self.begin_phase(Phase::End);
        self.happened(Moment::EndPhase);
        self.step = Some(Step::HandLimit);
    }

    pub(crate) fn discard(&mut self, side: Side, hand: usize) {
        let card = self[side].hand.remove(hand);
        self[card.owner].graveyard.push(card);
        self.events.push(Event::Discarded { side, card });
        self.happened(Moment::Discarded(card));
    }

    fn finish_turn(&mut self) {
        for player in &mut self.players {
            player.has_summoned = false;
            for monster in player.monsters.iter_mut().flatten() {
                monster.position_locked = false;
                monster.has_attacked = false;
            }
            for spell in player.spells.iter_mut().chain([&mut player.field]).flatten() {
                spell.ready |= !spell.face_up;
            }
        }
        self.active = self.active.other();
        self.turn += 1;
        self.begin_turn();
    }
}
