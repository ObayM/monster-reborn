use crate::duel::{Duel, Event, Phase, Position, Side};

impl Duel {
    pub(crate) fn can_attack(&self, side: Side, zone: usize) -> bool {
        self[side].monsters[zone].is_some_and(|m| m.position == Position::Attack && !m.has_attacked)
    }

    /// Nobody attacks in the very first turn.
    pub(crate) fn can_battle(&self, side: Side) -> bool {
        self.phase == Phase::Main1 && self.turn > 0 && (0..self[side].monsters.len()).any(|zone| self.can_attack(side, zone))
    }

    /// Without a target the attack goes at the other player.
    pub(crate) fn attack(&mut self, zone: usize, target: Option<usize>) {
        let side = self.active;
        self.events.push(Event::Attacked { side, zone, target });
        let Some(attacker) = &mut self[side].monsters[zone] else { return };
        attacker.has_attacked = true;
        attacker.position_locked = true;
        let id = attacker.card.id;
        let attack = self.stats(id).attack;
        match target {
            Some(target) => self.fight(side, zone, attack, target),
            None => self.lose_life(side.other(), attack),
        }
    }

    fn fight(&mut self, side: Side, zone: usize, attack: u16, target: usize) {
        let other = side.other();
        self.turn_up_target(other, target);
        let Some(defender) = self[other].monsters[target] else { return };
        let stats = self.stats(defender.card.id);
        let in_defense = defender.position != Position::Attack;
        let opposing = if in_defense { stats.defense } else { stats.attack };

        let attacker_dies = !in_defense && attack <= opposing && opposing > 0;
        let defender_dies = attack > opposing || !in_defense && attack == opposing && attack > 0;
        if attack > opposing && !in_defense {
            self.lose_life(other, attack - opposing);
        } else if opposing > attack {
            self.lose_life(side, opposing - attack);
        }
        if attacker_dies {
            self.destroy(side, zone);
        }
        if defender_dies {
            self.destroy(other, target);
        }
    }

    fn turn_up_target(&mut self, side: Side, zone: usize) {
        let Some(monster) = &mut self[side].monsters[zone] else { return };
        if monster.position == Position::Set {
            monster.position = Position::Defense;
            let card = monster.card;
            self.events.push(Event::TurnedUp { side, zone, card, position: Position::Defense });
        }
    }

    fn destroy(&mut self, side: Side, zone: usize) {
        if let Some(card) = self.send_to_graveyard(side, zone) {
            self.events.push(Event::Destroyed { side, zone, card });
        }
    }
}
