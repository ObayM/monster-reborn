//! What cards do every turn, or later in it.
use crate::card::Card;
use crate::duel::{Duel, Phase};
use crate::effect::{Effect, Moment, Use, EFFECT};
use crate::marks::PlayerMark;
use crate::rules::Duty;
use crate::table::Spot;
use crate::turn::Step;

/// The order of a card's duty, and where it lies.
pub(crate) type DutyPlace = (u8, usize);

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
    pub turns: u8,
    /// where among the duties
    pub order: DutyPlace,
    duty: &'static Duty,
    /// its player doesn't have to wait that long
    pub can_start_now: bool,
    pub by: Use,
}

impl Later {
    pub(crate) fn is_due(&self, phase: Phase) -> bool {
        self.phase == phase && self.turns == 0
    }
}

#[derive(Clone)]
pub(crate) struct PutOff {
    by: Use,
    pub can_be_answered: bool,
    run: fn(&mut Duel, &Use),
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
    /// The next card that does something in this phase, after the one that was there last.
    pub(crate) fn next_duty(&self, phase: Phase, last: Option<DutyPlace>) -> Option<(DutyPlace, Use, &'static Duty)> {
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

    /// The card that does what it does in this phase isn't done yet.
    pub fn go_on_with_duty(&mut self) {
        if let Some(Step::Duties(Some((order, place)))) = &mut self.step {
            (*order, *place) = place.checked_sub(1).map_or((order.saturating_sub(1), usize::MAX), |before| (*order, before));
        }
    }

    /// The other cards that do the same don't have their turn any more.
    pub fn skip_other_duties(&mut self) {
        if let Some(Step::Duties(Some((_, place)))) = &mut self.step {
            *place = usize::MAX;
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

    pub(crate) fn do_what_was_put_off(&mut self, last: Vec<Moment>) {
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
}
