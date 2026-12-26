use crate::duel::{Duel, Event, Monster, Phase, Position, Side, ZONES};
use crate::effect::{Cost, Moment, Use};
use crate::fighting::{Fighter, PLAIN};
use crate::marks::PlayerMark;
use crate::question::{Ask, Choice, Then};
use crate::rules::{Act, On};
use crate::table::Spot;
use crate::turn::Step;
use std::sync::Arc;

/// An attack from the moment the player picks it to its end.
#[derive(Clone)]
pub struct Fight {
    pub attacker: Fighter,
    /// None goes at the other player
    pub target: Option<Fighter>,
    /// what the other player loses when it goes at them
    pub direct_damage: u16,
    /// how many monsters the other player had, and how many of them could be attacked
    others: (usize, usize),
    /// where it goes on with another target
    again_from: FightStep,
    /// both monsters met. Until the end only counter traps and cards that fit the moment can be used
    pub has_begun: bool,
    /// the target was face down
    pub was_set: bool,
    /// they're off the table but not in the graveyard until everything else had its turn
    pub(crate) beaten: Vec<(Spot, Monster)>,
}

/// Before each of them cards can work and be used.
#[derive(Clone, Copy, PartialEq, Eq)]
pub(crate) enum FightStep {
    Pay,
    /// what other cards take for an attack
    Toll,
    Declare,
    /// turn the target up
    Meet,
    Compare,
    Result,
    /// a card in the hand can stop the damage
    Shield,
    Damage,
    /// what both monsters do now, and the target's flip effect
    AfterDamage,
    AtTheEnd,
    Destroy,
    End,
}

impl Duel {
    /// The attack that's going on.
    pub fn fight(&self) -> Option<&Fight> {
        self.fight.as_ref()
    }

    /// The attack that was declared, until both monsters meet.
    pub fn declared_attack(&self) -> Option<&Fight> {
        self.fight().filter(|fight| !fight.has_begun)
    }

    pub(crate) fn is_in_fight(&self) -> bool {
        self.fight().is_some_and(|fight| fight.has_begun)
    }

    pub(crate) fn can_attack(&self, spot: Spot) -> bool {
        let is_ready = |monster: &Monster| match monster.position {
            Position::Attack => !monster.has_attacked,
            Position::Defense => !monster.has_attacked && self.rules(monster.card).fighting.also_from_defense,
            _ => false,
        };
        let is_first = self.first_attacker.is_none_or(|first| self.card_at(spot) == Some(first));
        self.monster(spot).is_some_and(is_ready) && self.allows(Act::Attack(spot)) && (is_first || self.allows(Act::AttackToo))
    }

    pub(crate) fn can_declare_attack(&self, spot: Spot) -> bool {
        self.can_attack(spot) && self.allows(Act::DeclareAttack(spot)) && self.can_pay_for_attack(spot)
    }

    fn can_pay_for_attack(&self, spot: Spot) -> bool {
        self.fighter(spot, true).is_some_and(|fighter| self.can_pay(&fighter.as_use(), self.rules(fighter.card).fighting.cost))
    }

    /// The monsters this one can attack.
    pub(crate) fn attackable(&self, attacker: Spot) -> Vec<Spot> {
        let drawn = self.drawn_to(attacker);
        if !drawn.is_empty() {
            return drawn;
        }
        let can_fight = self.rules_at(attacker).map_or(PLAIN.can_fight, |rules| rules.fighting.can_fight);
        self.opposing(attacker).filter(|&spot| self.can_be_attacked(spot) && can_fight(self, attacker, spot)).collect()
    }

    /// The monsters with a card that makes this one attack them and no others.
    pub fn drawn_to(&self, attacker: Spot) -> Vec<Spot> {
        let draws =
            |from: Spot, spot| self.rules_at(from).and_then(|rules| rules.draws_attack).is_some_and(|draws| draws(self, from, spot));
        let can_draw = |from, spot| self.card_at(from).is_some_and(|card| !self.ignores(attacker, card) && !self.ignores(spot, card));
        self.opposing(attacker).filter(|&spot| self.working().any(|from| draws(from, spot) && can_draw(from, spot))).collect()
    }

    fn opposing(&self, attacker: Spot) -> impl Iterator<Item = Spot> + '_ {
        self.monsters().filter(move |spot| spot.side != attacker.side)
    }

    /// Nobody attacks in the very first turn.
    pub(crate) fn can_battle(&self, side: Side) -> bool {
        let can_begin = self.phase == Phase::Main1 && self.turn > 0 && !self.has_mark(side, PlayerMark::NoBattle);
        can_begin && (0..ZONES).any(|zone| self.can_declare_attack(Spot::monster(side, zone)))
    }

    pub(crate) fn begin_battle(&mut self) {
        self.begin_phase(Phase::Battle);
        for zone in 0..ZONES {
            let spot = Spot::monster(self.active, zone);
            let attacks = self.rules_at(spot).map_or(1, |rules| rules.fighting.attacks);
            if let Some(monster) = self.monster_mut(spot) {
                monster.has_attacked = false;
                monster.more_attacks = attacks - 1;
            }
        }
    }

    /// A player who can battle again is asked whether they want to, unless they go back to this battle.
    pub(crate) fn leave_battle(&mut self) {
        let side = self.active;
        if !self.has_mark(side, PlayerMark::OneMoreBattle) {
            return self.end_battle();
        }
        let answered = move |duel: &mut Duel, choice| {
            if choice == Choice::Back {
                return;
            }
            if choice == Choice::No {
                duel.take_mark(side, PlayerMark::OneMoreBattle);
            }
            duel.end_battle();
        };
        self.ask(side, Ask::NextBattle, Then::Go(Arc::new(answered)));
    }

    /// What follows on the battle phase.
    pub(crate) fn after_battle(&mut self) {
        self.drop_battle_marks();
        self.first_attacker = None;
        if self.take_mark(self.active, PlayerMark::OneMoreBattle) {
            self.begin_battle();
        } else {
            self.begin_phase(Phase::Main2);
        }
    }

    /// Even in the middle of an attack.
    pub fn end_battle(&mut self) {
        self.fight = None;
        self.step = Some(Step::EndBattle);
    }

    pub(crate) fn can_be_attacked(&self, spot: Spot) -> bool {
        self.monster(spot).is_some() && self.allows(Act::BeAttacked(spot))
    }

    /// Whether it can go at the other player.
    pub(crate) fn attacks_directly(&self, attacker: Spot) -> bool {
        let ignores_monsters = self.rules_at(attacker).is_some_and(|rules| (rules.fighting.directly)(self, attacker));
        self.attackable(attacker).is_empty() || ignores_monsters && self.drawn_to(attacker).is_empty()
    }

    fn others(&self, attacker: Spot) -> (usize, usize) {
        (self[attacker.side.other()].occupied().count(), self.attackable(attacker).len())
    }

    /// Without a target the attack goes at the other player.
    pub(crate) fn attack(&mut self, attacker: Spot, target: Option<Spot>) {
        let Some(fighter) = self.fighter(attacker, true) else { return };
        self.fight = Some(Fight {
            attacker: fighter,
            target: target.and_then(|spot| self.fighter(spot, false)),
            direct_damage: 0,
            others: self.others(attacker),
            again_from: FightStep::Toll,
            has_begun: false,
            was_set: false,
            beaten: Vec::new(),
        });
        self.step = Some(Step::Fight(FightStep::Pay));
    }

    pub(crate) fn run_fight(&mut self, step: FightStep) {
        let Some(fight) = &self.fight else { return };
        let Fighter { spot: attacker, card, .. } = fight.attacker;
        let next = match step {
            FightStep::Pay => {
                let by = fight.attacker.as_use();
                self.pay_for_attack(&by, self.rules(card).fighting.cost);
                FightStep::Toll
            }
            FightStep::Toll => {
                if !self.goes_on(FightStep::Toll) {
                    return;
                }
                self.first_attacker = self.first_attacker.or(self.card_at(attacker));
                for from in self.working().collect::<Vec<_>>() {
                    if let Some(toll) = self.rules_at(from).and_then(|rules| rules.toll) {
                        toll(self, from, attacker);
                    }
                }
                FightStep::Declare
            }
            FightStep::Declare => {
                let others = self.others(attacker);
                self.change_fight(|fight| fight.others = others);
                if !self.goes_on(FightStep::Declare) {
                    return;
                }
                let target = self.fight().and_then(|fight| fight.target).map(|target| target.spot);
                self.events.push(Event::Attacked { attacker, target });
                let moment = Moment::Attack { attacker, target };
                self.trigger_all(On::OpponentAttacks, attacker.side.other(), Some(moment));
                self.happened(moment);
                FightStep::Meet
            }
            FightStep::Meet => {
                if !self.goes_on(FightStep::Declare) {
                    return;
                }
                self.mark_attacked(attacker);
                self.meet();
                self.happened_when_met();
                FightStep::Compare
            }
            FightStep::Compare => {
                let (attack, opposing) = self.compare();
                self.happened(Moment::Compared { attack, opposing });
                FightStep::Result
            }
            FightStep::Result => {
                self.work_out_result();
                FightStep::Shield
            }
            FightStep::Shield => {
                self.offer_shield();
                FightStep::Damage
            }
            FightStep::Damage => {
                self.deal_damage();
                FightStep::AfterDamage
            }
            FightStep::AfterDamage => {
                self.after_damage();
                FightStep::AtTheEnd
            }
            FightStep::AtTheEnd => {
                self.both_do(|duel, me, other| (duel.rules(me.card).fighting.at_the_end)(duel, me, other));
                FightStep::Destroy
            }
            FightStep::Destroy => {
                self.destroy_beaten();
                FightStep::End
            }
            FightStep::End => {
                if self.is_in_fight() {
                    self.both_do(|duel, me, _| {
                        if duel.works(me.spot) && duel.is_still_there(me) {
                            (duel.rules(me.card).fighting.afterwards)(duel, me);
                        }
                    });
                }
                self.fight = None;
                return;
            }
        };
        self.step = Some(Step::Fight(next));
    }

    pub(crate) fn change_fight(&mut self, change: impl FnOnce(&mut Fight)) {
        if let Some(fight) = &mut self.fight {
            change(fight);
        }
    }

    pub fn call_off_attack(&mut self, attacker: Spot) {
        self.mark_attacked(attacker);
        self.fight = None;
        self.step = None;
    }

    fn pay_for_attack(&mut self, by: &Use, cost: Cost) {
        match cost {
            Cost::Life(amount) => self.lose_life(by.user, amount),
            Cost::Tribute(..) => {
                let paid = Then::Go(Arc::new(|duel, choice| {
                    if let Choice::Spot(spot) = choice {
                        duel.tribute(spot);
                    }
                }));
                self.ask(by.user, Ask::Tribute(self.tributes(by, cost)), paid);
            }
            _ => {}
        }
    }

    /// Whether the attack goes on as it is. It's called off when the attacker is gone or can't attack any more, and
    /// needs another target when the monsters on the other side changed.
    fn goes_on(&mut self, step: FightStep) -> bool {
        let Some(Fight { attacker, target, others, .. }) = self.fight.clone() else { return false };
        if !self.is_still_there(&attacker) {
            self.fight = None;
            return false;
        }
        let spot = attacker.spot;
        if !self.can_attack(spot) {
            self.call_off_attack(spot);
            return false;
        }
        let drawn = self.drawn_to(spot);
        let is_good = target.map_or_else(
            || self.attacks_directly(spot),
            |target| self.is_still_there(&target) && (drawn.is_empty() || drawn.contains(&target.spot)),
        );
        if is_good && self.others(spot) == others {
            return true;
        }
        self.lock_position(spot);
        self.change_fight(|fight| fight.again_from = step);
        self.pick_target(attacker);
        false
    }

    fn pick_target(&mut self, attacker: Fighter) {
        let targets = self.attackable(attacker.spot);
        if targets.is_empty() {
            self.aim(None);
        } else if let [only] = self.drawn_to(attacker.spot)[..] {
            self.aim(Some(only));
        } else if self.attacks_directly(attacker.spot) {
            let answered = move |duel: &mut Duel, choice| match choice {
                Choice::Yes => duel.aim(None),
                _ => duel.ask(attacker.side(), Ask::AttackTarget(targets.clone()), Then::AttackTarget),
            };
            self.ask(attacker.side(), Ask::YesOrNo(attacker.card), Then::Go(Arc::new(answered)));
        } else {
            self.ask(attacker.side(), Ask::AttackTarget(targets), Then::AttackTarget);
        }
    }

    /// The attack goes on with this target.
    pub(crate) fn aim(&mut self, target: Option<Spot>) {
        let Some(fight) = &self.fight else { return };
        let (others, step) = (self.others(fight.attacker.spot), fight.again_from);
        let target = target.and_then(|spot| self.fighter(spot, false));
        self.change_fight(|fight| (fight.target, fight.others) = (target, others));
        self.step = Some(Step::Fight(step));
    }

    /// The player doesn't want any of the new targets.
    pub(crate) fn give_up_attack(&mut self) {
        if let Some(fight) = &self.fight {
            self.call_off_attack(fight.attacker.spot);
        }
    }

    /// An effect turns the attack to another monster.
    pub fn redirect_attack(&mut self, target: Spot) {
        let Some(target) = self.fighter(target, false) else { return };
        self.change_fight(|fight| fight.target = Some(target));
        if let Some(fight) = &self.fight {
            self.mark_attacked(fight.attacker.spot);
        }
        self.fight_at_once();
    }

    /// An effect makes another monster attack instead. That doesn't count as its own attack.
    pub fn replace_attacker(&mut self, attacker: Spot) {
        let Some(attacker) = self.fighter(attacker, true) else { return };
        if let Some(fight) = &self.fight {
            self.mark_attacked(fight.attacker.spot);
        }
        self.change_fight(|fight| fight.attacker = attacker);
        self.fight_at_once();
    }

    /// Everything up to the damage, with nothing in between.
    fn fight_at_once(&mut self) {
        self.meet();
        self.compare();
        self.work_out_result();
        self.deal_damage();
        self.step = Some(Step::Fight(FightStep::AfterDamage));
    }

    /// The attack does nothing any more, but what follows a fight still comes.
    pub fn break_off_fight(&mut self) {
        self.compare();
        self.step = Some(Step::Fight(FightStep::AfterDamage));
    }

    fn meet(&mut self) {
        let Some(Fight { attacker, target, .. }) = self.fight.clone() else { return };
        if let Some(state) = self.state_mut(attacker.spot) {
            state.has_fought = true;
        }
        let was_set = target.is_some_and(|target| !self.is_face_up(target.spot));
        if let Some(target) = target.filter(|_| was_set) {
            self.turn_up_as_it_lies(target.spot);
        }
        self.change_fight(|fight| (fight.has_begun, fight.was_set) = (true, was_set));
    }

    fn happened_when_met(&mut self) {
        let Some(Fight { attacker, target, .. }) = self.fight.clone() else { return };
        if let Some(target) = target {
            self.trigger(On::Attacked, target.card, target.side(), Some(target.spot));
        }
        self.happened(Moment::Met { attacker: attacker.spot, target: target.map(|target| target.spot) });
    }

    pub(crate) fn mark_attacked(&mut self, spot: Spot) {
        if let Some(monster) = self.monster_mut(spot) {
            monster.position_locked = true;
            match monster.more_attacks.checked_sub(1) {
                Some(left) => monster.more_attacks = left,
                None => monster.has_attacked = true,
            }
        }
    }
}
