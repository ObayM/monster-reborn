use crate::card::{Card, Kind};
use crate::duel::{Duel, Side};
use crate::effect::{Moment, Targets, Use};
use crate::leaving::Leaving;
use crate::question::{Ask, Then};
use crate::rules::Act;
use crate::table::Spot;

const LONGEST: usize = 16;

/// One card on the chain. The last one works first.
#[derive(Clone)]
pub struct Link {
    pub by: Use,
    pub is_negated: bool,
    /// it was destroyed by what negated it, so it doesn't even do what it does when it's negated
    pub(crate) is_destroyed: bool,
    /// this card takes the place of its player's traps when it would destroy them
    pub(crate) decoy: Option<Spot>,
    /// it goes to the graveyard even if it's a card that stays
    pub is_used_up: bool,
    /// it's only laid down
    pub(crate) is_idle: bool,
    /// it does what it does right now
    pub(crate) is_working: bool,
    /// it wasn't paid for or has no targets, so it leaves the chain before it begins
    pub(crate) is_dropped: bool,
}

impl Link {
    pub(crate) fn new(by: Use) -> Self {
        Link {
            by,
            is_negated: false,
            is_destroyed: false,
            decoy: None,
            is_used_up: false,
            is_idle: false,
            is_working: false,
            is_dropped: false,
        }
    }
}

/// What the chain does next.
#[derive(Clone, Copy, PartialEq, Eq)]
pub(crate) enum ChainStep {
    Pay(usize),
    PickTarget(usize),
    PickMore(usize),
    /// a card that wasn't paid for or didn't get any targets leaves the chain
    Picked(usize),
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

    /// The card that does something right now.
    pub(crate) fn working_link(&self) -> Option<&Link> {
        self.chain.last().filter(|link| link.is_working)
    }

    /// What just happened and can be answered.
    pub fn moments(&self) -> &[Moment] {
        &self.moments
    }

    /// Something happened that cards can be used on. While cards are put on the chain that doesn't count.
    pub(crate) fn happened(&mut self, moment: Moment) {
        if self.is_building_chain() {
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
        if self.is_together == 0 && !self.is_building_chain() {
            self.moments.clear();
            self.window = None;
        }
        self.is_together += 1;
        all(self);
        self.is_together -= 1;
    }

    /// The rest of what the card does counts as happening at the same time, even with questions in between.
    pub fn all_at_once(&mut self) {
        self.is_together += 1;
        self.moments.clear();
        self.window = None;
    }

    /// Or tidying up after it.
    fn is_building_chain(&self) -> bool {
        self.chain_step.is_some_and(|step| !matches!(step, ChainStep::Work | ChainStep::Finish))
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

    /// The original only asks about cards that have something to do with what happened.
    fn fits_moment(&self, by: &Use) -> bool {
        let kind = self.kind(by.card);
        match by.moment {
            None => true,
            Some(Moment::Attack { .. }) => true,
            Some(Moment::EndPhase) => by.user != self.active,
            Some(Moment::BattleEnds) if by.user == self.active => false,
            Some(Moment::DrawPhaseOver) => by.user != self.active && matches!(kind, Kind::Trap(_)),
            Some(Moment::Summoned { .. }) if kind.is_monster() => true,
            Some(moment) => (self.rules(by.card).fits)(&moment),
        }
    }

    /// Whether that's the last thing that happened.
    pub fn has_just_left(&self, card: Card) -> bool {
        self.moments
            .iter()
            .any(|moment| matches!(moment, Moment::LeftTable { card: left, .. } | Moment::DestroyedInBattle { card: left, .. } if left.id == card.id))
    }

    pub(crate) fn begin_chain(&mut self) {
        let count = self.waiting.len().min(LONGEST);
        self.chain = self.waiting.drain(..count).map(Link::new).collect();
        self.chain_step = Some(ChainStep::Pay(0));
        self.stuck = 0;
    }

    pub(crate) fn run_chain(&mut self, step: ChainStep) {
        let next = match step {
            ChainStep::Pay(i) => {
                self.picking_for = i;
                let by = self.chain[i].by.clone();
                if by.spot.is_none() && !by.is_power {
                    self.show_in_graveyard(by.card);
                }
                if let Some(state) = self.own_state(&by) {
                    state.was_used = true;
                }
                self.pay(&by, by.effect.cost);
                ChainStep::PickTarget(i)
            }
            ChainStep::PickTarget(i) if self.chain[i].is_dropped => ChainStep::Picked(i),
            ChainStep::PickTarget(i) => {
                self.picking_for = i;
                let by = self.chain[i].by.clone();
                self.pick(&by, by.effect.target);
                ChainStep::PickMore(i)
            }
            ChainStep::PickMore(i) => {
                let by = self.chain[i].by.clone();
                self.pick(&by, by.effect.also);
                ChainStep::Picked(i)
            }
            ChainStep::Picked(i) => {
                let link = &self.chain[i];
                let is_dropped = link.is_dropped || matches!(link.by.effect.target, Targets::UpTo(..)) && link.by.targets.is_empty();
                if is_dropped {
                    let link = self.chain.remove(i);
                    self.set_in_use(&link.by, false);
                }
                match i + !is_dropped as usize {
                    next if next < self.chain.len() => ChainStep::Pay(next),
                    _ if self.chain.is_empty() => ChainStep::End,
                    _ => ChainStep::AskFirst,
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
                if let Some(link) = self.chain.last_mut() {
                    link.is_working = true;
                }
                let runs = |link: &&Link| link.by.effect.always_runs || !self.is_stopped(link);
                if let Some(link) = self.chain.last().filter(|link| !link.is_idle && !link.is_destroyed).filter(runs) {
                    let by = link.by.clone();
                    (by.effect.run)(self, &by);
                }
                ChainStep::Finish
            }
            ChainStep::Finish => {
                self.is_together = 0;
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
                        self.take_off_table(spot, Leaving::UsedUp, &[]);
                    }
                }
                self.settle();
                self.chain_step = None;
                return;
            }
        };
        self.chain_step = Some(next);
    }

    /// A spell or trap from the table can be negated until it works, even when it's gone by then. A monster's effect is
    /// stopped by whatever forbids to use it.
    pub(crate) fn is_stopped(&self, link: &Link) -> bool {
        let card = link.by.card;
        let is_forbidden = self.kind(card).is_monster() && !self.allows(Act::Use(card));
        link.is_negated || is_forbidden || link.by.spot.is_some_and(|spot| self.is_card_negated(card, spot))
    }

    /// Whether the card that does what it always does is negated.
    pub fn is_stopped_now(&self) -> bool {
        self.chain.last().is_some_and(|link| self.is_stopped(link))
    }

    fn ask_answer(&mut self, side: Side) {
        let spots = if self.chain.len() < LONGEST { self.usable_spots(side) } else { Vec::new() };
        if !spots.is_empty() {
            self.ask(side, Ask::Answer(spots), Then::Chain);
        }
    }

    fn finish_link(&mut self) {
        if let Some(link) = self.chain.last().filter(|link| !link.is_destroyed && !link.by.is_power) {
            let (user, card) = (link.by.user, link.by.card);
            if link.by.spot.is_some() {
                self.pay_for_stolen(user, card);
            }
        }
        let Some(link) = self.chain.pop() else { return };
        let Some(spot) = link.by.spot else { return };
        if self.card_at(spot) != Some(link.by.card) {
            return;
        }
        self.set_in_use(&link.by, false);
        if link.is_used_up || !self.kind(link.by.card).stays() && !self.rules(link.by.card).stays {
            self.used_up.push((spot, link.by.card));
        }
    }

    /// The card that's being paid for or gets its targets now.
    pub(crate) fn using(&mut self) -> &mut Use {
        &mut self.chain[self.picking_for].by
    }
}
