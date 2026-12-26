use crate::card::Card;
use crate::duel::{Duel, Event, Monster, Phase, Position, Side, ZONES};
use crate::effect::{Moment, Use};
use crate::question::{Ask, Then};
use crate::table::{Leaving, Spot, Zone};
use crate::turn::Step;

/// An attack from its declaration to its end.
#[derive(Clone)]
pub(crate) struct Fight {
    pub(crate) attacker: Spot,
    attacking: Card,
    /// None goes at the other player
    target: Option<(Spot, Card)>,
    /// how many monsters the other player had then
    monsters: usize,
    /// they're off the table but not in the graveyard until flip effects had their turn
    beaten: Vec<(Spot, Monster)>,
}

impl Duel {
    pub(crate) fn can_attack(&self, spot: Spot) -> bool {
        self.monster(spot).is_some_and(|m| m.position == Position::Attack && !m.has_attacked)
            && !self.working().any(|from| self.rules_at(from).and_then(|rules| rules.stops_attack).is_some_and(|stops| stops(self, spot)))
    }

    /// Nobody attacks in the very first turn.
    pub(crate) fn can_battle(&self, side: Side) -> bool {
        self.phase == Phase::Main1 && self.turn > 0 && (0..ZONES).any(|zone| self.can_attack(Spot::monster(side, zone)))
    }

    /// Without a target the attack goes at the other player.
    pub(crate) fn attack(&mut self, attacker: Spot, target: Option<Spot>) {
        let Some(attacking) = self.card_at(attacker) else { return };
        let target = target.and_then(|spot| Some((spot, self.card_at(spot)?)));
        let monsters = self[attacker.side.other()].occupied().count();
        self.events.push(Event::Attacked { attacker, target: target.map(|(spot, _)| spot) });
        self.happened(Moment::Attack { attacker, target: target.map(|(spot, _)| spot) });
        self.step = Some(Step::Fight(Fight { attacker, attacking, target, monsters, beaten: Vec::new() }));
    }

    /// After both players had their say about the attack.
    pub(crate) fn fight(&mut self, mut fight: Fight) {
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
        match fight.target {
            Some((target, _)) => self.hit_monster(&mut fight, target),
            None => self.battle_damage(other, self.stats(attacker).attack),
        }
        self.step = Some(Step::FinishFight(fight));
    }

    fn hit_monster(&mut self, fight: &mut Fight, target: Spot) {
        let was_set = !self.is_face_up(target);
        if was_set {
            self.turn_up(target, Position::Defense);
        }
        let Some(defender) = self.monster(target) else { return };
        let (card, in_defense) = (defender.card, defender.position != Position::Attack);
        let (attack, stats) = (self.stats(fight.attacker).attack, self.stats(target));
        let opposing = if in_defense { stats.defense } else { stats.attack };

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
        if was_set {
            self.queue_flip(target, card);
        }
    }

    fn battle_damage(&mut self, side: Side, amount: u16) {
        if amount > 0 {
            self.lose_life(side, amount);
            self.happened(Moment::BattleDamage(side));
        }
    }

    pub(crate) fn finish_fight(&mut self, fight: Fight) {
        self.together(|duel| {
            for (spot, monster) in fight.beaten {
                duel.bury(spot, monster.card, monster.equips, Leaving::DestroyedInBattle, &[]);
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

    pub(crate) fn queue_flip(&mut self, spot: Spot, card: Card) {
        if let Some(effect) = &self.rules(card).flip {
            self.queue(Use::new(card, spot.side, Some(spot), effect));
        }
    }
}
