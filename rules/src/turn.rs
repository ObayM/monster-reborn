use crate::duel::{Duel, Event, Phase, HAND_LIMIT};

impl Duel {
    pub(crate) fn begin_turn(&mut self) {
        let (side, turn) = (self.active, self.turn);
        self.events.push(Event::TurnBegan { side, turn });
        self.draw(side);
        if self.outcome.is_none() {
            self.begin_phase(Phase::Main1);
        }
    }

    pub(crate) fn begin_phase(&mut self, phase: Phase) {
        self.phase = phase;
        self.events.push(Event::PhaseBegan(phase));
    }

    /// The turn ends by itself, unless there are too many cards in the hand.
    pub(crate) fn begin_end_phase(&mut self) {
        self.begin_phase(Phase::End);
        self.finish_turn();
    }

    pub(crate) fn must_discard(&self) -> bool {
        self.phase == Phase::End && self[self.active].hand.len() > HAND_LIMIT
    }

    pub(crate) fn discard(&mut self, hand: usize) {
        let side = self.active;
        let card = self[side].hand.remove(hand);
        self[side].graveyard.push(card);
        self.events.push(Event::Discarded { side, card });
        self.finish_turn();
    }

    fn finish_turn(&mut self) {
        if self.must_discard() {
            return;
        }
        for player in &mut self.players {
            player.has_summoned = false;
            for monster in player.monsters.iter_mut().flatten() {
                monster.position_locked = false;
                monster.has_attacked = false;
            }
        }
        self.active = self.active.other();
        self.turn += 1;
        self.begin_turn();
    }
}
