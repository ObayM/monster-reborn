use crate::card::{Card, Kind, Trap};
use crate::duel::{Duel, Event, Phase, Side, ZONES};
use crate::effect::{Act, Cost, Fits, Moment, Target, Targets, Use};
use crate::question::{Ask, Choice, Then};
use crate::table::{Leaving, Spot, Zone};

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
    fn new(by: Use) -> Self {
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

    /// The table without the field card, and the hand in the player's own turn.
    fn own_places(&self, side: Side) -> impl Iterator<Item = Spot> {
        let hand = if side == self.active { self[side].hand.len() } else { 0 };
        let table = (0..ZONES).map(Zone::Monster).chain((0..ZONES).map(Zone::Spell));
        table.chain((0..hand).map(Zone::Hand)).map(move |zone| Spot { side, zone })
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
            Some(Moment::BattleEnds) if by.user == self.active => false,
            Some(Moment::DrawPhaseOver) => by.user != self.active && matches!(kind, Kind::Trap(_)),
            Some(Moment::Summoned { .. }) if kind.is_monster() => true,
            Some(moment) => (self.rules(by.card).fits)(&moment),
        }
    }

    /// Uses the spell or trap that lies face down here on nothing in particular, even if its player doesn't want to.
    /// Whether that's allowed now.
    pub fn use_set_card(&mut self, spot: Spot) -> bool {
        let by = self.set_card_to_use(spot, None);
        by.map(|by| self.turn_up_to_use(by)).is_some()
    }

    /// Using the set card here on this and nothing else, if that's allowed.
    pub(crate) fn set_card_to_use(&self, spot: Spot, moment: Option<Moment>) -> Option<Use> {
        let card = self.spell(spot).filter(|spell| spell.ready && !spell.face_up)?.card;
        let mut by = Use::new(card, spot.side, Some(spot), self.rules(card).activate.as_ref()?);
        by.moment = moment;
        self.can_use(&by).then_some(by)
    }

    pub(crate) fn turn_up_to_use(&mut self, by: Use) {
        if let Some(Some(spell)) = by.spot.and_then(|spot| self.spell_slot(spot)) {
            spell.face_up = true;
        }
        self.start(by);
    }

    /// Using the spell or trap that lies here, if that's allowed now.
    pub(crate) fn usable(&self, user: Side, spot: Spot) -> Option<Use> {
        let card = self.card_at(spot)?;
        let kind = self.kind(card);
        let is_out = self.is_face_up(spot);
        let is_monster_in_hand = kind.is_monster() && matches!(spot.zone, Zone::Hand(_));
        let effect = match self.rules_at(spot)? {
            rules if is_out => &rules.power,
            rules if is_monster_in_hand => &rules.from_hand,
            rules => &rules.activate,
        }
        .as_ref()?;
        match spot.zone {
            _ if is_out => self.state(spot).filter(|state| !state.in_use && !(effect.once_a_turn && state.was_used)).map(|_| ())?,
            _ if is_monster_in_hand => (self.moments.is_empty() && self.can_play(user, card)).then_some(())?,
            Zone::Hand(_) => {
                if !matches!(kind, Kind::Spell(_)) || user != self.active || !self.can_play(user, card) || !self.allows(Act::UseAtOnce) {
                    return None;
                }
                self.spell_room(user, card)?;
            }
            _ => self.spell(spot).filter(|spell| spell.ready).map(|_| ())?,
        }
        if kind.is_monster() && self.chain.iter().any(|link| link.by.spot == Some(spot)) {
            return None;
        }
        let mut by = Use::new(card, user, Some(spot), effect);
        by.is_power = is_out;
        by.answers = self.chain.len().checked_sub(1);
        let is_its_phase = match self.phase {
            Phase::Standby => effect.in_standby,
            _ if effect.in_standby => return None,
            phase => user == self.active && matches!(phase, Phase::Main1 | Phase::Main2),
        };
        let nothing_happened = self.moments.is_empty() && !self.put_off.iter().any(|it| it.can_be_answered);
        let enough = match self.chain.last() {
            Some(link) => self.speed(&link.by).max(2),
            None if is_its_phase && (nothing_happened || kind.is_monster()) => 1,
            None => 2,
        };
        if self.speed(&by) < enough {
            return None;
        }
        let can_use = |by: &Use| (!self.is_in_fight() || self.works_in_fight(by)) && self.can_use(by);
        if self.moments.is_empty() {
            by.moment = self.chain.last().and_then(|link| link.by.moment);
            return can_use(&by).then_some(by);
        }
        self.moments.iter().find_map(|&moment| {
            by.moment = Some(moment);
            can_use(&by).then(|| by.clone())
        })
    }

    fn speed(&self, by: &Use) -> u8 {
        self.kind(by.card).speed() + by.effect.is_quick as u8
    }

    fn works_in_fight(&self, by: &Use) -> bool {
        self.kind(by.card) == Kind::Trap(Trap::Counter)
            || by.moment.is_some_and(|moment| moment.is_of_fight() && (self.rules(by.card).fits)(&moment))
    }

    pub(crate) fn can_use(&self, by: &Use) -> bool {
        self.allows(Act::Use(by.card)) && self.can_pay(by, by.effect.cost) && (by.effect.can_use)(self, by) && self.has_targets(by)
    }

    fn has_targets(&self, by: &Use) -> bool {
        match by.effect.target {
            Targets::Each(all) => {
                let mut by = by.clone();
                while let Some(&target) = self.targets(&by).first() {
                    by.targets.push(target);
                }
                by.targets.len() == all.len()
            }
            target => !target.are_cards() || !self.targets(by).is_empty(),
        }
    }

    pub(crate) fn can_pay(&self, by: &Use, cost: Cost) -> bool {
        match cost {
            Cost::Free => true,
            Cost::Life(amount) => self[by.user].life > amount.saturating_add(self.toll(by)),
            Cost::Discard(count) => self.fitting_in_hand(by, |duel, card| duel.allows(Act::DiscardAsCost(card))).len() >= count,
            Cost::DiscardOne(fits) => !self.fitting_in_hand(by, fits).is_empty(),
            Cost::Tribute(count, _) => self.tributes(by, cost).len() >= count,
            Cost::Offer(cost) => self.can_pay(by, *cost),
            Cost::PowerNow | Cost::Other(_) => true,
        }
    }

    pub(crate) fn pay(&mut self, by: &Use, cost: Cost) {
        match cost {
            Cost::Free => {}
            Cost::Life(amount) => self.lose_life(by.user, amount),
            Cost::Discard(count) => self.ask(by.user, Ask::Discard, Then::Pay(count - 1)),
            Cost::DiscardOne(fits) => self.ask_spot(by.user, by, self.fitting_in_hand(by, fits), |duel, by, spot| {
                if let Zone::Hand(hand) = spot.zone {
                    duel.discard_as_cost(by.user, hand);
                }
            }),
            Cost::Tribute(count, _) => self.ask(by.user, Ask::Tribute(self.tributes(by, cost)), Then::Pay(count - 1)),
            Cost::Offer(cost) => {
                let is_too_late = by.spot.is_none() && !self.has_just_left(by.card);
                if is_too_late || !self.can_pay(by, *cost) {
                    self.not_paid();
                } else {
                    self.ask(by.user, Ask::YesOrNo(by.card), Then::PayOffer(cost));
                }
            }
            Cost::PowerNow => match &self.rules(by.card).power {
                Some(power) if (power.can_use)(self, by) && self.can_pay(by, power.cost) => {
                    self.ask_yes_or_no(by.user, by, |duel, by, yes| {
                        duel.chain[duel.picking_for].is_idle = !yes;
                        if yes {
                            duel.pay(by, power.cost);
                        }
                    });
                }
                _ => self.chain[self.picking_for].is_idle = true,
            },
            Cost::Other(pay) => pay(self, by),
        }
    }

    /// Whether that's the last thing that happened.
    pub fn has_just_left(&self, card: Card) -> bool {
        self.moments
            .iter()
            .any(|moment| matches!(moment, Moment::LeftTable { card: left, .. } | Moment::DestroyedInBattle { card: left, .. } if left.id == card.id))
    }

    /// The effect that's being paid for doesn't happen.
    pub fn not_paid(&mut self) {
        if let Some(link) = self.chain.get_mut(self.picking_for) {
            link.is_dropped = true;
        }
    }

    /// Whether the player pays for the card after all.
    pub(crate) fn answer_offer(&mut self, wanted: bool, cost: Cost) {
        let link = &mut self.chain[self.picking_for];
        link.is_dropped = !wanted;
        if wanted {
            let by = link.by.clone();
            self.pay(&by, cost);
        }
    }

    pub(crate) fn targets(&self, by: &Use) -> Vec<Target> {
        let on_table = |fits: Fits, is_picked| {
            let is_new = |spot| !by.targets.iter().any(|target| target.spot == Some(spot));
            let can_pick =
                |spot| if is_picked { is_new(spot) && self.allows(Act::Target(spot, by.card)) } else { self.can_try(spot, by.card) };
            let cards = self.table().filter_map(|spot| Some(Target { card: self.card_at(spot)?, spot: Some(spot) }));
            cards.filter(|target| target.spot.is_some_and(|spot| fits(self, by, spot) && can_pick(spot))).collect()
        };
        match by.effect.target {
            Targets::All(fits) => on_table(fits, false),
            Targets::OnTable(fits) | Targets::UpTo(_, fits) => on_table(fits, true),
            Targets::Each(all) => all.get(by.targets.len()).map_or(Vec::new(), |&fits| on_table(fits, true)),
            Targets::InGraveyard(fits) => {
                let cards = [by.user, by.user.other()].into_iter().flat_map(|side| self[side].graveyard.iter().copied());
                cards.filter(|&card| fits(self, by, card)).map(|card| Target { card, spot: None }).collect()
            }
            _ => Vec::new(),
        }
    }

    /// The monsters that can be given up for a card.
    pub(crate) fn tributes(&self, by: &Use, cost: Cost) -> Vec<Spot> {
        match cost {
            Cost::Offer(cost) => self.tributes(by, *cost),
            Cost::Tribute(_, fits) => self.possible_tributes(by.user).into_iter().filter(|&spot| fits(self, by, spot)).collect(),
            _ => Vec::new(),
        }
    }

    pub(crate) fn can_tribute(&self, spot: Spot) -> bool {
        self.monster(spot).is_some() && self.allows(Act::Tribute(spot))
    }

    pub(crate) fn pay_tribute(&mut self, spot: Spot, more: usize) {
        let Some(card) = self.card_at(spot) else { return };
        let stats = self.stats(spot);
        self.tribute(spot);
        let by = &mut self.chain[self.picking_for].by;
        by.tributes.push((card, stats));
        if more > 0 {
            let by = by.clone();
            self.ask(by.user, Ask::Tribute(self.tributes(&by, by.effect.cost)), Then::Pay(more - 1));
        }
    }

    /// Turns the card up or lays it on the table, and puts it on the chain.
    pub(crate) fn use_card(&mut self, side: Side, spot: Spot) {
        if let Some(by) = self.usable(side, spot) {
            self.use_at_once(by);
        }
    }

    /// Without looking again whether it's allowed.
    pub(crate) fn use_at_once(&mut self, mut by: Use) {
        let (Some(spot), side) = (by.spot, by.user) else { return };
        if let Zone::Hand(hand) = spot.zone {
            if self.kind(by.card).is_monster() && self.rules(by.card).as_equip.is_none() {
                self.pay_toll(side);
                self.discard_as_cost(side, hand);
                by.spot = None;
            } else {
                by.spot = self.lay_spell(side, hand, true);
            }
        }
        let since = self.next_number();
        if let Some(Some(spell)) = by.spot.and_then(|spot| self.spell_slot(spot)).filter(|slot| slot.is_some_and(|spell| !spell.face_up)) {
            spell.face_up = true;
            spell.state.since = since;
        }
        // the original forgets by now what happened, and a card that needs that is stuck on the table. The next one is
        // used without paying or picking targets for it
        if self.moments.is_empty() && by.moment.take().is_some() && !self.can_use(&by) {
            self.set_in_use(&by, true);
            self.stuck += 1;
            self.chain_step = Some(ChainStep::AskFirst);
            return;
        }
        self.events.push(Event::Used { side, card: by.card });
        if self.chain_step.is_some() {
            self.set_in_use(&by, true);
            self.chain.push(Link::new(by));
            self.chain_step = Some(if self.stuck > 0 { ChainStep::AskFirst } else { ChainStep::Pay(self.chain.len() - 1) });
            self.stuck = self.stuck.saturating_sub(1);
        } else {
            self.set_in_use(&by, true);
            self.waiting.push(by);
        }
    }

    fn set_in_use(&mut self, by: &Use, in_use: bool) {
        if let Some(state) = self.own_state(by).filter(|_| !by.is_power) {
            state.in_use = in_use;
        }
    }

    /// An effect that starts by itself, as soon as nothing else is going on.
    pub(crate) fn queue(&mut self, by: Use) {
        if self.before_leaving.as_deref().unwrap_or(self).can_use(&by) {
            self.start(by);
        }
    }

    pub(crate) fn start(&mut self, by: Use) {
        self.set_in_use(&by, true);
        self.events.push(Event::Used { side: by.user, card: by.card });
        self.waiting.push(by);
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

    fn pick(&mut self, by: &Use, what: Targets) {
        match what {
            Targets::None | Targets::All(_) | Targets::User | Targets::Opponent => {}
            Targets::Player => self.ask(by.user, Ask::Player(by.card), Then::Player),
            Targets::Option(count) => self.ask(by.user, Ask::Option(by.card, count), Then::Option),
            Targets::Ask(ask) => ask(self, by),
            Targets::UpTo(..) => self.offer_targets(),
            Targets::Each(_) if !self.has_targets(by) => {}
            _ => self.ask_target(by),
        }
    }

    /// The card that's being paid for or gets its targets now.
    pub(crate) fn using(&mut self) -> &mut Use {
        &mut self.chain[self.picking_for].by
    }

    /// These cards in graveyards are what the card being used works on.
    pub fn target_cards(&mut self, cards: Vec<Card>) {
        cards.iter().for_each(|&card| self.show_in_graveyard(card));
        self.using().targets = cards.into_iter().map(Target::from).collect();
    }

    pub(crate) fn target_picked(&mut self, choice: Choice) {
        let target = match choice {
            Choice::Spot(spot) => self.card_at(spot).map(|card| Target { card, spot: Some(spot) }),
            Choice::Card(card) => {
                self.show_in_graveyard(card);
                Some(Target { card, spot: None })
            }
            _ => None,
        };
        let by = &mut self.chain[self.picking_for].by;
        by.targets.extend(target);
        match by.effect.target {
            Targets::UpTo(most, _) if by.targets.len() < most => self.offer_targets(),
            Targets::Each(all) if by.targets.len() < all.len() => {
                let by = by.clone();
                self.ask_target(&by);
            }
            _ => {}
        }
    }

    /// Has the user pick one of these places, if there are several.
    pub fn target_one_of(&mut self, by: &Use, spots: Vec<Spot>) {
        match spots[..] {
            [only] => self.target_picked(Choice::Spot(only)),
            _ => self.ask_target_of(by, spots),
        }
    }

    pub fn ask_target_of(&mut self, by: &Use, spots: Vec<Spot>) {
        if !spots.is_empty() {
            let choices = spots.into_iter().map(Choice::Spot).collect();
            self.ask(by.user, Ask::Target(choices), Then::Target { can_pass: false });
        }
    }

    /// Asks whether the player wants to pick one more.
    pub(crate) fn offer_targets(&mut self) {
        let by = self.chain[self.picking_for].by.clone();
        if !self.targets(&by).is_empty() {
            self.ask(by.user, Ask::YesOrNo(by.card), Then::MoreTargets);
        }
    }

    pub(crate) fn pick_more_targets(&mut self, wanted: bool) {
        if wanted {
            let by = self.chain[self.picking_for].by.clone();
            self.ask_target(&by);
        }
    }

    /// For cards that decide on their own what they ask about: a target among these.
    pub fn pick_target_among(&mut self, by: &Use, spots: &[Spot]) {
        let choices = spots.iter().map(|&spot| Choice::Spot(spot)).collect();
        self.ask(by.user, Ask::Target(choices), Then::Target { can_pass: false });
    }

    pub fn pick_option(&mut self, option: usize) {
        self.chain[self.picking_for].by.option = option;
    }

    fn ask_target(&mut self, by: &Use) {
        let choices: Vec<Choice> = self.targets(by).into_iter().map(Choice::from).collect();
        if !choices.is_empty() {
            let can_pass = matches!(by.effect.target, Targets::UpTo(..));
            self.ask(by.user, Ask::Target(choices), Then::Target { can_pass });
        }
    }

    /// A card that's used or picked from the graveyard comes to lie on top.
    pub(crate) fn show_in_graveyard(&mut self, card: Card) {
        let graveyard = &mut self[card.owner].graveyard;
        if let Some(place) = graveyard.iter().position(|&other| other == card) {
            graveyard[place..].rotate_left(1);
        }
    }
}
