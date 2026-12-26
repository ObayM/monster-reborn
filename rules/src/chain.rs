use crate::card::{Card, Kind, Trap};
use crate::duel::{Duel, Event, Phase, Side};
use crate::effect::{Cost, Moment, Target, Targets, Use};
use crate::question::{Ask, Choice, Then};
use crate::table::{Leaving, Spot, Zone};

const LONGEST: usize = 16;

/// One card on the chain. The last one works first.
#[derive(Clone)]
pub struct Link {
    pub by: Use,
    pub is_negated: bool,
    /// it goes to the graveyard even if it's a card that stays
    pub is_used_up: bool,
}

/// What the chain does next.
#[derive(Clone, Copy, PartialEq, Eq)]
pub(crate) enum ChainStep {
    Pay(usize),
    PickTarget(usize),
    /// the first to answer is the opponent of the player who used the last card
    AskFirst,
    AskSecond,
    Work,
    Finish,
    End,
}

/// Both players are asked whether they use a card on what just happened, the turn player first.
#[derive(Clone, Copy)]
pub(crate) enum Window {
    First,
    Second,
}

impl Duel {
    pub fn chain(&self) -> &[Link] {
        &self.chain
    }

    /// Something happened that cards can be used on. While a chain works nobody can.
    pub(crate) fn happened(&mut self, moment: Moment) {
        if self.chain_step.is_some() {
            return;
        }
        if self.is_together == 0 {
            self.moments.clear();
        }
        self.moments.push(moment);
        self.window = Some(Window::First);
    }

    /// Everything that happens in here happens at the same time.
    pub(crate) fn together(&mut self, all: impl FnOnce(&mut Duel)) {
        if self.is_together == 0 && self.chain_step.is_none() {
            self.moments.clear();
            self.window = None;
        }
        self.is_together += 1;
        all(self);
        self.is_together -= 1;
    }

    pub(crate) fn ask_window(&mut self, window: Window) {
        let side = match window {
            Window::First => self.active,
            Window::Second => self.active.other(),
        };
        if self.is_worth_asking(side) {
            let spots = self.usable_spots(side);
            return self.ask(side, Ask::Answer(spots), Then::Window);
        }
        self.pass_window(window);
    }

    pub(crate) fn pass_window(&mut self, window: Window) {
        self.window = match window {
            Window::First => Some(Window::Second),
            Window::Second => None,
        };
        if self.window.is_none() {
            self.moments.clear();
        }
    }

    fn is_worth_asking(&self, side: Side) -> bool {
        self.own_places(side).any(|spot| self.usable(side, spot).is_some_and(|by| self.fits_moment(&by)))
    }

    /// The table without the field card, and the hand in the player's own turn.
    fn own_places(&self, side: Side) -> impl Iterator<Item = Spot> {
        let hand = if side == self.active { self[side].hand.len() } else { 0 };
        let spells = (0..self[side].spells.len()).map(Zone::Spell);
        spells.chain((0..hand).map(Zone::Hand)).map(move |zone| Spot { side, zone })
    }

    fn usable_spots(&self, side: Side) -> Vec<Spot> {
        self.own_places(side).filter(|&spot| self.usable(side, spot).is_some()).collect()
    }

    /// The original only asks about cards that have something to do with what happened.
    fn fits_moment(&self, by: &Use) -> bool {
        let kind = self.kind(by.card);
        match by.moment {
            None => true,
            Some(Moment::Attack { .. }) => true,
            Some(Moment::EndPhase) => by.user != self.active,
            Some(Moment::DrawPhaseOver) => by.user != self.active && matches!(kind, Kind::Trap(_)),
            Some(moment) => (self.rules(by.card).fits)(&moment),
        }
    }

    /// Using the spell or trap that lies here, if that's allowed now.
    pub(crate) fn usable(&self, user: Side, spot: Spot) -> Option<Use> {
        let card = self.card_at(spot)?;
        let effect = self.rules(card).activate.as_ref()?;
        let kind = self.kind(card);
        match spot.zone {
            Zone::Hand(_) => {
                if !matches!(kind, Kind::Spell(_)) || user != self.active {
                    return None;
                }
                self.spell_room(user, card)?;
            }
            _ => self.spell(spot).filter(|spell| spell.ready && !spell.face_up).map(|_| ())?,
        }
        let mut by = Use::new(card, user, Some(spot), effect);
        by.answers = self.chain.len().checked_sub(1);
        let enough = match self.chain.last() {
            Some(link) => self.kind(link.by.card).speed().max(2),
            None if self.moments.is_empty() && user == self.active && matches!(self.phase, Phase::Main1 | Phase::Main2) => 1,
            None => 2,
        };
        if kind.speed() < enough {
            return None;
        }
        let can_use = |by: &Use| (!self.in_fight || self.works_in_fight(by)) && self.can_use(by);
        if self.moments.is_empty() {
            return can_use(&by).then_some(by);
        }
        self.moments.iter().find_map(|&moment| {
            by.moment = Some(moment);
            can_use(&by).then(|| by.clone())
        })
    }

    fn works_in_fight(&self, by: &Use) -> bool {
        self.kind(by.card) == Kind::Trap(Trap::Counter) || by.moment.is_some_and(|moment| (self.rules(by.card).fits)(&moment))
    }

    pub(crate) fn can_use(&self, by: &Use) -> bool {
        let player = &self[by.user];
        let from_hand = matches!(by.spot, Some(Spot { zone: Zone::Hand(_), .. }));
        let can_pay = match by.effect.cost {
            Cost::Free => true,
            Cost::Life(amount) => player.life > amount,
            Cost::Discard(count) => player.hand.len() >= count + from_hand as usize,
        };
        let has_target = matches!(by.effect.target, Targets::None) || !self.targets(by).is_empty();
        can_pay && (by.effect.can_use)(self, by) && has_target
    }

    pub(crate) fn targets(&self, by: &Use) -> Vec<Target> {
        match by.effect.target {
            Targets::None => Vec::new(),
            Targets::OnTable(fits) => {
                let spots = self.table().filter(|&spot| fits(self, by, spot));
                spots.filter_map(|spot| Some(Target { card: self.card_at(spot)?, spot: Some(spot) })).collect()
            }
            Targets::InGraveyard(fits) => {
                let cards = [by.user, by.user.other()].into_iter().flat_map(|side| self[side].graveyard.iter().copied());
                cards.filter(|&card| fits(self, by, card)).map(|card| Target { card, spot: None }).collect()
            }
        }
    }

    /// Turns the card up or lays it on the table, and puts it on the chain.
    pub(crate) fn use_card(&mut self, side: Side, spot: Spot) {
        let Some(mut by) = self.usable(side, spot) else { return };
        if let Zone::Hand(hand) = spot.zone {
            by.spot = self.lay_spell(side, hand, true);
        }
        if let Some(Some(spell)) = by.spot.and_then(|spot| self.spell_slot(spot)) {
            spell.face_up = true;
            spell.in_use = true;
        }
        self.events.push(Event::Used { side, card: by.card });
        if self.chain_step.is_some() {
            self.chain.push(Link { by, is_negated: false, is_used_up: false });
            self.chain_step = Some(ChainStep::Pay(self.chain.len() - 1));
        } else {
            self.waiting.push(by);
        }
    }

    /// An effect that starts by itself, as soon as nothing else is going on.
    pub(crate) fn queue(&mut self, by: Use) {
        if self.can_use(&by) {
            self.waiting.push(by);
        }
    }

    pub(crate) fn begin_chain(&mut self) {
        let count = self.waiting.len().min(LONGEST);
        self.chain = self.waiting.drain(..count).map(|by| Link { by, is_negated: false, is_used_up: false }).collect();
        self.chain_step = Some(ChainStep::Pay(0));
    }

    pub(crate) fn run_chain(&mut self, step: ChainStep) {
        let next = match step {
            ChainStep::Pay(i) => {
                self.show_in_graveyard(self.chain[i].by.card);
                let by = &self.chain[i].by;
                let user = by.user;
                match by.effect.cost {
                    Cost::Free => {}
                    Cost::Life(amount) => self.lose_life(user, amount),
                    Cost::Discard(count) => self.ask(user, Ask::Discard, Then::Pay(count - 1)),
                }
                ChainStep::PickTarget(i)
            }
            ChainStep::PickTarget(i) => {
                let by = &self.chain[i].by;
                let choices: Vec<Choice> = self.targets(by).into_iter().map(Choice::from).collect();
                if !choices.is_empty() {
                    self.picking_for = i;
                    self.ask(by.user, Ask::Target(choices), Then::Target);
                }
                if i + 1 < self.chain.len() {
                    ChainStep::Pay(i + 1)
                } else {
                    ChainStep::AskFirst
                }
            }
            ChainStep::AskFirst => {
                self.settle();
                self.ask_answer(self.chain[self.chain.len() - 1].by.user.other());
                ChainStep::AskSecond
            }
            ChainStep::AskSecond => {
                self.ask_answer(self.chain[self.chain.len() - 1].by.user);
                ChainStep::Work
            }
            ChainStep::Work => {
                self.moments.clear();
                self.window = None;
                if let Some(link) = self.chain.last().filter(|link| !link.is_negated) {
                    let by = link.by.clone();
                    (by.effect.run)(self, &by);
                }
                ChainStep::Finish
            }
            ChainStep::Finish => {
                self.finish_link();
                self.settle();
                if self.chain.is_empty() {
                    ChainStep::End
                } else {
                    ChainStep::Work
                }
            }
            ChainStep::End => {
                for (spot, card) in std::mem::take(&mut self.used_up) {
                    if self.card_at(spot) == Some(card) {
                        self.together(|duel| duel.take_off_table(spot, Leaving::UsedUp, &[]));
                    }
                }
                self.settle();
                self.chain_step = None;
                return;
            }
        };
        self.chain_step = Some(next);
    }

    fn ask_answer(&mut self, side: Side) {
        let spots = if self.chain.len() < LONGEST { self.usable_spots(side) } else { Vec::new() };
        if !spots.is_empty() {
            self.ask(side, Ask::Answer(spots), Then::Chain);
        }
    }

    fn finish_link(&mut self) {
        let Some(link) = self.chain.pop() else { return };
        let Some(spot) = link.by.spot else { return };
        if self.card_at(spot) != Some(link.by.card) {
            return;
        }
        if let Some(Some(spell)) = self.spell_slot(spot) {
            spell.in_use = false;
        }
        if link.is_used_up || !self.kind(link.by.card).stays() {
            self.used_up.push((spot, link.by.card));
        }
    }

    pub(crate) fn target_picked(&mut self, choice: Choice) {
        let target = match choice {
            Choice::Spot(spot) => self.card_at(spot).map(|card| Target { card, spot: Some(spot) }),
            Choice::Card(card) => {
                self.show_in_graveyard(card);
                Some(Target { card, spot: None })
            }
            Choice::Position(_) => None,
        };
        let link = self.picking_for;
        self.chain[link].by.targets.extend(target);
    }

    /// A card that's used or picked from the graveyard comes to lie on top.
    fn show_in_graveyard(&mut self, card: Card) {
        let graveyard = &mut self[card.owner].graveyard;
        if let Some(place) = graveyard.iter().position(|&other| other == card) {
            graveyard[place..].rotate_left(1);
        }
    }
}
