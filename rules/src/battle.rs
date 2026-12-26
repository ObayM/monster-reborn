use crate::card::Card;
use crate::duel::{Duel, Event, Monster, Phase, Position, Side, ZONES};
use crate::effect::{Act, Moment, On};
use crate::question::{Ask, Then};
use crate::table::{Leaving, Spot, Zone};
use crate::turn::Step;

/// An attack from its declaration to its end.
#[derive(Clone)]
pub(crate) struct Fight {
    step: FightStep,
    pub(crate) attacker: Spot,
    attacking: Card,
    /// None goes at the other player
    target: Option<(Spot, Card)>,
    /// how many monsters the other player had then
    monsters: usize,
    /// the target was face down
    was_set: bool,
    /// the attack, and what stands against it
    strength: (u16, u16),
    /// they're off the table but not in the graveyard until flip effects had their turn
    beaten: Vec<(Spot, Monster)>,
}

/// Before all but the first step both players can use cards that fit.
#[derive(Clone, Copy)]
enum FightStep {
    /// see whether the attack still goes on, and turn the target up
    Meet,
    Compare,
    Damage,
    Finish,
}

impl Duel {
    fn can_attack(&self, spot: Spot) -> bool {
        self.monster(spot).is_some_and(|m| m.position == Position::Attack && !m.has_attacked) && self.allows(Act::Attack(spot))
    }

    pub(crate) fn can_declare_attack(&self, spot: Spot) -> bool {
        self.can_attack(spot) && self.allows(Act::DeclareAttack(spot))
    }

    /// Nobody attacks in the very first turn.
    pub(crate) fn can_battle(&self, side: Side) -> bool {
        self.phase == Phase::Main1 && self.turn > 0 && (0..ZONES).any(|zone| self.can_declare_attack(Spot::monster(side, zone)))
    }

    /// Without a target the attack goes at the other player.
    pub(crate) fn attack(&mut self, attacker: Spot, target: Option<Spot>) {
        let Some(attacking) = self.card_at(attacker) else { return };
        let target = target.and_then(|spot| Some((spot, self.card_at(spot)?)));
        let monsters = self[attacker.side.other()].occupied().count();
        self.events.push(Event::Attacked { attacker, target: target.map(|(spot, _)| spot) });
        self.happened(Moment::Attack { attacker, target: target.map(|(spot, _)| spot) });
        let step = FightStep::Meet;
        self.step =
            Some(Step::Fight(Fight { step, attacker, attacking, target, monsters, was_set: false, strength: (0, 0), beaten: Vec::new() }));
    }

    pub(crate) fn fight(&mut self, fight: Fight) {
        match fight.step {
            FightStep::Meet => self.meet(fight),
            FightStep::Compare => self.compare(fight),
            FightStep::Damage => self.deal_damage(fight),
            FightStep::Finish => self.finish_fight(fight),
        }
    }

    /// After both players had their say about the attack.
    fn meet(&mut self, mut fight: Fight) {
        let attacker = fight.attacker;
        if self.card_at(attacker) != Some(fight.attacking) {
            return;
        }
        if !self.can_attack(attacker) {
            return self.mark_attacked(attacker);
        }
        let other = attacker.side.other();
        let monsters: Vec<Spot> = (0..ZONES).map(|zone| Spot::monster(other, zone)).filter(|&spot| self.monster(spot).is_some()).collect();
        if monsters.len() != fight.monsters || fight.target.is_some_and(|(spot, card)| self.card_at(spot) != Some(card)) {
            if monsters.is_empty() {
                return self.attack(attacker, None);
            }
            return self.ask(attacker.side, Ask::AttackTarget(monsters), Then::AttackTarget(fight));
        }
        self.in_fight = true;
        self.mark_attacked(attacker);
        let target = fight.target.map(|(spot, _)| spot);
        if let Some(spot) = target.filter(|&spot| !self.is_face_up(spot)) {
            fight.was_set = true;
            self.turn_up(spot, Position::Defense);
        }
        self.happened(Moment::Met { attacker, target });
        fight.step = FightStep::Compare;
        self.step = Some(Step::Fight(fight));
    }

    fn compare(&mut self, mut fight: Fight) {
        let attack = self.stats(fight.attacker).attack;
        let opposing = fight.target.map_or(0, |(target, _)| {
            let stats = self.stats(target);
            if self.is_defending(target) {
                stats.defense
            } else {
                stats.attack
            }
        });
        fight.strength = (attack, opposing);
        self.happened(Moment::Compared { attack, opposing });
        fight.step = FightStep::Damage;
        self.step = Some(Step::Fight(fight));
    }

    fn deal_damage(&mut self, mut fight: Fight) {
        let (attack, opposing) = fight.strength;
        fight.step = FightStep::Finish;
        let Some((target, card)) = fight.target else {
            self.battle_damage(fight.attacker.side.other(), attack);
            self.step = Some(Step::Fight(fight));
            return;
        };
        let in_defense = self.is_defending(target);
        let attacker_loses = !in_defense && attack <= opposing && opposing > 0;
        let target_loses = attack > opposing || !in_defense && attack == opposing && attack > 0;
        for (spot, loses) in [(fight.attacker, attacker_loses), (target, target_loses)] {
            if let (Zone::Monster(zone), true) = (spot.zone, loses) {
                fight.beaten.extend(self[spot.side].monsters[zone].take().map(|monster| (spot, monster)));
            }
        }
        if attack > opposing && !in_defense {
            self.battle_damage(target.side, attack - opposing);
        } else if opposing > attack {
            self.battle_damage(fight.attacker.side, opposing - attack);
        }
        if fight.was_set {
            self.trigger(On::Flip, card, target.side, Some(target));
        }
        self.step = Some(Step::Fight(fight));
    }

    fn is_defending(&self, spot: Spot) -> bool {
        self.monster(spot).is_some_and(|monster| monster.position != Position::Attack)
    }

    fn battle_damage(&mut self, side: Side, amount: u16) {
        if amount > 0 {
            self.lose_life(side, amount);
            self.happened(Moment::BattleDamage(side));
        }
    }

    fn finish_fight(&mut self, fight: Fight) {
        self.together(|duel| {
            for (spot, monster) in fight.beaten {
                duel.put_away(spot, monster.card, monster.ties, Leaving::DestroyedInBattle, &[]);
            }
        });
        self.in_fight = false;
    }

    pub(crate) fn mark_attacked(&mut self, spot: Spot) {
        if let Some(monster) = self.monster_mut(spot) {
            monster.has_attacked = true;
            monster.position_locked = true;
        }
    }
}
