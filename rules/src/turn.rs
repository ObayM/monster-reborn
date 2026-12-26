use crate::battle::FightStep;
use crate::card::{Card, Kind};
use crate::chain::Window;
use crate::duel::{Duel, Event, Outcome, Phase, Side, HAND_LIMIT};
use crate::effect::{Act, Duty, Effect, Moment, Use, EFFECT};
use crate::question::{Ask, Then};
use crate::table::{Spot, Zone};
use crate::ties::PlayerMark;

/// The order of a card's duty, and where it lies.
type DutyPlace = (u8, usize);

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

/// Monsters that are destroyed when a turn ends go one after another, those of a battle together.
const DOOM: Duty = Duty {
    order: 6,
    in_graveyard: false,
    run: |duel, _| {
        if duel.phase == Phase::Battle {
            let doomed: Vec<Spot> = duel.monsters().filter(|&spot| duel.is_doomed(spot)).collect();
            duel.duty_of = doomed.first().map(|spot| spot.side.other());
            return duel.destroy(&doomed);
        }

        for spot in duel.monsters().collect::<Vec<_>>() {
            let is_over = duel.has_no_turns_left(spot);
            if is_over || duel.is_doomed(spot) {
                // when its turns are over that's the opponent's doing
                duel.duty_of = Some(if is_over { spot.side.other() } else { spot.side });
                duel.destroy(&[spot]);
            }
        }
    },
};

/// What cards cost in the standby phase comes after everything they do.
pub(crate) const UPKEEP: u8 = 100;

/// So are cards that were stolen for this turn.
const RETURN: Duty = Duty {
    order: 19,
    in_graveyard: false,
    run: |duel, _| {
        for side in [duel.active, duel.active.other()] {
            for hand in (0..duel[side].hand.len()).rev() {
                if duel.has_mark(side, PlayerMark::Stole(duel[side].hand[hand])) {
                    duel.discard(side, hand);
                }
            }
            let is_stolen = |&spot: &Spot| {
                spot.side == side
                    && !duel.is_face_up(spot)
                    && duel.card_at(spot).is_some_and(|card| duel.has_mark(side, PlayerMark::Stole(card)))
            };
            let stolen: Vec<Spot> = duel.spells().filter(is_stolen).collect();
            stolen.into_iter().for_each(|spot| duel.send_to_graveyard(&[spot]));
        }
    },
};

/// Something a card still does later, even when it's gone.
#[derive(Clone)]
pub(crate) struct Later {
    phase: Phase,
    /// so many turns after this one
    turns: u8,
    /// where among the duties
    order: DutyPlace,
    duty: &'static Duty,
    /// its player doesn't have to wait that long
    pub can_start_now: bool,
    pub by: Use,
}

#[derive(Clone)]
pub(crate) struct PutOff {
    by: Use,
    pub can_be_answered: bool,
    run: fn(&mut Duel, &Use),
}

impl Later {
    fn is_due(&self, phase: Phase) -> bool {
        self.phase == phase && self.turns == 0
    }
}

/// What a card left for the end of the turn starts then.
const LATER: Duty = Duty { order: 0, in_graveyard: false, run: |duel, by| duel.queue(by.clone()) };

const OFFER: Duty = Duty {
    order: 0,
    in_graveyard: false,
    run: |duel, by| {
        if duel.can_use(by) {
            duel.ask_yes_or_no(by.user, by, |duel, by, yes| {
                if yes {
                    duel.queue(by.clone());
                    duel.go_on_with_duty();
                }
            });
        }
    },
};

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
                let no_limit = self.working().any(|spot| self.rules_at(spot).is_some_and(|rules| rules.no_hand_limit));
                if self[self.active].hand.len() > HAND_LIMIT && !no_limit {
                    self.step = Some(Step::HandLimit);
                    self.ask(self.active, Ask::Discard, Then::HandLimit);
                } else {
                    self.finish_turn();
                }
            }
        }
    }

    /// The next card that does something in this phase, after the one that was there last.
    fn next_duty(&self, phase: Phase, last: Option<DutyPlace>) -> Option<(DutyPlace, Use, &'static Duty)> {
        let on_table = self.table().map(|spot| (Some(spot), self.card_at(spot).filter(|_| self.has_duties(spot))));
        let graveyards = [self.active, self.active.other()].into_iter().flat_map(|side| self[side].graveyard.iter());
        let cards = on_table.chain(graveyards.map(|&card| (None, Some(card)))).enumerate();
        let duties = cards.filter_map(|(place, (spot, card))| {
            let card = card?;
            let rules = spot.map_or(Some(self.rules(card)), |spot| self.rules_at(spot))?;
            let duty = match phase {
                Phase::Standby => &rules.standby,
                Phase::Battle => &rules.battle_end,
                _ => &rules.end,
            };
            let duty = duty.as_ref()?;
            let user = spot.map_or(card.owner, |spot| spot.side);
            (duty.in_graveyard == spot.is_none()).then(|| ((duty.order, place), Use::new(card, user, spot, &EFFECT), duty))
        });
        let has_turns = |spot| phase == Phase::End && self.monster(spot).is_some_and(|monster| monster.turns_left.is_some());
        let doomed = self.monsters().find(|&spot| self.is_doomed(spot) || has_turns(spot));
        let doom = doomed.and_then(|spot| Some(((DOOM.order, 0), Use::new(self.card_at(spot)?, spot.side, Some(spot), &EFFECT), &DOOM)));
        let stolen = self.players.iter().flat_map(|player| &player.marks).find_map(|&(mark, _)| match mark {
            PlayerMark::Stole(card) if phase == Phase::End => Some(card),
            _ => None,
        });
        let give_back = stolen.map(|card| ((RETURN.order, 0), Use::new(card, self.active, None, &EFFECT), &RETURN));
        let later = self.later.iter().filter(|later| later.is_due(phase)).map(|later| (later.order, later.by.clone(), later.duty));
        let duties = duties.chain(doom).chain(give_back).chain(later).filter(|(place, ..)| Some(*place) > last);
        let next = duties.min_by_key(|(place, ..)| *place);
        next.filter(|((order, _), ..)| !self.is_turn_skipped || phase != Phase::End || *order <= DOOM.order)
    }

    /// Cards that lie face down only have something to do if they can be used in the standby phase.
    fn has_duties(&self, spot: Spot) -> bool {
        self.is_face_up(spot) || self.rules_at(spot).and_then(|rules| rules.activate).is_some_and(|effect| effect.in_standby)
    }

    /// This starts at the end of the turn. Two of the same card do that only once.
    pub fn start_later(&mut self, by: &Use, order: (u8, usize), can_start_now: bool, effect: &'static Effect) {
        let by = Use { is_power: can_start_now, ..Use::new(by.card, by.user, None, effect) };
        self.later.retain(|later| (later.by.card.id, later.by.user) != (by.card.id, by.user));
        self.later.push(Later { phase: Phase::End, turns: 0, order, duty: &LATER, can_start_now, by });
        self.later.sort_by_key(|later| later.order);
    }

    /// The card does this in that phase, so many turns after this one.
    pub fn do_later(&mut self, by: &Use, phase: Phase, turns: u8, duty: &'static Duty) {
        // the first player's before the other's, and the oldest first
        let before = self.later.iter().filter(|later| later.by.user == by.user).map(|later| later.order.1 + 1);
        let order = (duty.order, before.max().unwrap_or(by.user as usize * 1000));
        self.later.push(Later { phase, turns, order, duty, can_start_now: false, by: by.clone() });
    }

    /// The card that does what it does in this phase isn't done yet.
    pub fn go_on_with_duty(&mut self) {
        if let Some(Step::Duties(Some((order, place)))) = &mut self.step {
            (*order, *place) = place.checked_sub(1).map_or((order.saturating_sub(1), usize::MAX), |before| (*order, before));
        }
    }

    /// This only happens after the next card that does something in this phase. Until then the others see the table as it is and
    /// nobody can answer.
    pub fn put_off(&mut self, by: Use, can_be_answered: bool, run: fn(&mut Duel, &Use)) {
        self.put_off.push(PutOff { by, can_be_answered, run });
    }

    pub fn put_off_spots(&self) -> Vec<Spot> {
        self.put_off.iter().flat_map(|it| &it.by.targets).filter_map(|target| target.spot).collect()
    }

    /// Nobody gets to answer what happened or was put off so far.
    pub fn leave_unanswered(&mut self) {
        self.put_off.iter_mut().for_each(|it| it.can_be_answered = false);
        self.moments.clear();
    }

    fn do_what_was_put_off(&mut self, last: Vec<Moment>) {
        for PutOff { by, can_be_answered, run } in std::mem::take(&mut self.put_off) {
            let before = self.moments.clone();
            run(self, &by);
            if !can_be_answered {
                self.moments = before;
            }
        }
        if !last.is_empty() {
            self.moments = last;
        }
        self.window = self.window.filter(|_| !self.moments.is_empty());
    }

    /// The other cards that do the same don't have their turn any more.
    pub fn skip_other_duties(&mut self) {
        if let Some(Step::Duties(Some((_, place)))) = &mut self.step {
            *place = usize::MAX;
        }
    }

    /// Its player can start this once until the turn ends, and is asked about it then.
    pub fn allow_today(&mut self, by: &Use, order: (u8, usize), effect: &'static Effect) {
        let by = Use { is_power: true, ..Use::new(by.card, by.user, None, effect) };
        self.later.push(Later { phase: Phase::End, turns: 0, order, duty: &OFFER, can_start_now: true, by });
    }

    pub(crate) fn start_now(&mut self, card: Card) {
        if let Some(place) = self.later.iter().position(|later| later.by.card == card) {
            let later = self.later.remove(place);
            self.queue(later.by);
        }
    }

    /// What follows by itself from how the table looks: cards that stop working, equips that don't fit any more,
    /// monsters that change sides. Hands with a card everybody saw are shuffled.
    pub(crate) fn settle(&mut self) {
        while self.settle_once() {}
    }

    fn settle_once(&mut self) -> bool {
        if self.settle_negation() || self.settle_cards() {
            return true;
        }
        for side in [self.active, self.active.other()] {
            let is_shown = self.is_hand_shown(side);
            let player = &mut self.players[side as usize];
            if is_shown {
                player.shuffle_hand = true;
            } else if std::mem::take(&mut player.shuffle_hand) {
                self.random.shuffle_cards(&mut player.hand);
            }
        }
        let monsters: Vec<Spot> = self.monsters().collect();
        monsters.into_iter().any(|spot| self.settle_monster(spot))
    }

    fn is_hand_shown(&self, side: Side) -> bool {
        self.working().any(|spot| self.rules_at(spot).and_then(|rules| rules.shows_hand).is_some_and(|shows| shows(self, spot, side)))
    }

    fn settle_cards(&mut self) -> bool {
        let settling = self.table().enumerate().filter(|&(_, spot)| self.is_face_up(spot)).filter_map(|(place, spot)| {
            let card = self.card_at(spot)?;
            let settles = self.rules_at(spot)?.settles?;
            Some((settles.order, place, settles.run, Use::new(card, spot.side, Some(spot), &EFFECT)))
        });
        let mut settling: Vec<_> = settling.collect();
        settling.sort_by_key(|&(order, place, ..)| (order, place));
        settling.into_iter().any(|(_, _, run, by)| run(self, &by))
    }

    /// Whoever had to draw from an empty deck loses, or whose opponent has cards that win, or who has no life points, in this order.
    fn is_won(&mut self) -> bool {
        if self.outcome.is_none() {
            let sides = [Side::A, Side::B];
            let wins = |spot: Spot| self.rules_at(spot).and_then(|rules| rules.wins).is_some_and(|wins| wins(self, spot));
            let in_hand = |side: Side| (0..self[side].hand.len()).any(|hand| wins(Spot { side, zone: Zone::Hand(hand) }));
            let on_table = |side: Side| self.working().any(|spot| spot.side == side && wins(spot));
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
        let skips = &mut self.players[self.active as usize].skips;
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
