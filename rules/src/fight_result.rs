//! Who wins a fight and what it costs.

use crate::battle::Fight;
use crate::card::Card;
use crate::duel::{Duel, Side};
use crate::effect::Moment;
use crate::fighting::Fighter;
use crate::leaving::Leaving;
use crate::marks::PlayerMark;
use crate::question::{Ask, Choice, Then};
use crate::rules::{Act, On};
use crate::table::Zone;
use crate::worth::Change;
use std::sync::Arc;

impl Duel {
    /// Works out what the attack and the monster against it are worth.
    pub(crate) fn compare(&mut self) -> (u16, u16) {
        let Some(mut fight) = self.fight.take() else { return (0, 0) };
        if let Some(target) = &mut fight.target {
            self.measure(target, Some(&fight.attacker));
        }
        self.measure(&mut fight.attacker, fight.target.as_ref());
        let strength = (fight.attacker.attack, fight.target.map_or(0, |target| target.opposing()));
        self.fight = Some(fight);
        strength
    }

    /// Who is beaten and what it costs. Beaten monsters leave the table right away.
    pub(crate) fn work_out_result(&mut self) {
        let Some(mut fight) = self.fight.take() else { return };
        let attacker = &mut fight.attacker;
        let (attack, opposing) = (attacker.attack, fight.target.map_or(0, |target| target.opposing()));
        let Some(target) = &mut fight.target else {
            fight.direct_damage = if self.allows(Act::BattleDamage(attacker.side().other())) { attack } else { 0 };
            self.fight = Some(fight);
            return;
        };
        attacker.is_beaten = !target.is_defending && attack <= opposing && opposing > 0;
        target.is_beaten = attack > opposing || !target.is_defending && attack == opposing && attack > 0;
        attacker.damage = opposing.saturating_sub(attack);
        if !target.is_defending || self.pierces(attacker, target.side()) {
            target.damage = attack.saturating_sub(opposing);
        }
        for fighter in [&mut *attacker, &mut *target] {
            if self.has_mark(fighter.side(), PlayerMark::SafeInBattle) {
                (fighter.is_beaten, fighter.damage) = (false, 0);
            }
        }
        if target.is_defending && attack > opposing && self.pierces(attacker, attacker.side()) {
            (attacker.damage, attacker.hurts_itself) = (attack - opposing, true);
        }
        self.ways_to_fight(attacker).into_iter().for_each(|how| (how.result)(self, attacker, target));
        self.ways_to_fight(target).into_iter().for_each(|how| (how.result)(self, target, attacker));
        for fighter in [attacker, target] {
            if !self.allows(Act::BattleDamage(fighter.side())) {
                fighter.damage = 0;
            }
            if let (Zone::Monster(zone), true) = (fighter.spot.zone, fighter.is_beaten) {
                fight.beaten.extend(self[fighter.side()].monsters[zone].take().map(|monster| (fighter.spot, monster)));
            }
        }
        self.fight = Some(fight);
    }

    /// A player who is about to lose life points in the other one's attack can stop it with a card from the hand.
    pub(crate) fn offer_shield(&mut self) {
        let Some(fight) = &self.fight else { return };
        let side = fight.attacker.side().other();
        let is_shield = |duel: &Duel, card: &Card| duel.rules(*card).shields && duel.allows(Act::Use(*card));
        if fight.target.map_or(fight.direct_damage, |target| target.damage) == 0 {
            return;
        }
        let Some(&card) = self[side].hand.iter().find(|card| is_shield(self, card)) else { return };
        let answered = move |duel: &mut Duel, choice| {
            if choice == Choice::Yes {
                if let Some(place) = duel[side].hand.iter().position(|&other| other == card) {
                    duel.discard_as_cost(side, place);
                    duel.pay_toll(side);
                }
                duel.change_fight(|fight| match &mut fight.target {
                    Some(target) => target.damage = 0,
                    None => fight.direct_damage = 0,
                });
            }
        };
        self.ask(side, Ask::YesOrNo(card), Then::Go(Arc::new(answered)));
    }

    pub(crate) fn deal_damage(&mut self) {
        let Some(Fight { attacker, target, direct_damage, .. }) = self.fight.clone() else { return };
        self.together(|duel| {
            if let Some(target) = target {
                duel.battle_damage(attacker.side(), attacker.damage, if attacker.hurts_itself { &attacker } else { &target });
            }
            duel.share_damage(&attacker);
            let (side, damage) = target.map_or((attacker.side().other(), direct_damage), |target| (target.side(), target.damage));
            duel.battle_damage(side, damage, &attacker);
            if let Some(target) = target {
                duel.share_damage(&target);
            }
        });
    }

    fn battle_damage(&mut self, side: Side, amount: u16, by: &Fighter) {
        if amount == 0 {
            return;
        }
        self.lose_life(side, amount);
        if by.side() != side {
            self.trigger(On::DealtDamage, by.card, by.side(), Some(by.spot));
            self.trigger_all(On::OwnMonsterDealtDamage, by.side(), None);
        }
        self.happened(Moment::BattleDamage(side));
    }

    fn share_damage(&mut self, me: &Fighter) {
        if self.rules(me.card).fighting.shares_damage && self.absorbed(me.spot).is_some() {
            self.damage(me.side().other(), me.damage);
        }
    }

    pub(crate) fn after_damage(&mut self) {
        self.both_do(|duel, me, other| {
            (duel.rules(me.card).fighting.after_damage)(duel, me, other);
            duel.trigger(On::Fought, me.card, me.side(), Some(me.spot));
        });
        let flipped = self.fight().and_then(|fight| fight.target.filter(|_| fight.was_set));
        if let Some(target) = flipped {
            self.start_flip_effect(target.card, target.spot);
        }
    }

    /// First the attacker, then the target. Nothing in an attack on a player.
    pub(crate) fn both_do(&mut self, act: impl Fn(&mut Duel, &Fighter, &Fighter)) {
        if let Some(Fight { attacker, target: Some(target), .. }) = self.fight.clone() {
            act(self, &attacker, &target);
            act(self, &target, &attacker);
        }
    }

    pub(crate) fn destroy_beaten(&mut self) {
        let Some(fight) = &mut self.fight else { return };
        let beaten = std::mem::take(&mut fight.beaten);
        let mut fighters = [Some(fight.attacker), fight.target];
        self.together(|duel| {
            for (spot, monster) in beaten {
                duel.put_away(spot, monster.card, Some(monster), Leaving::DestroyedInBattle, &[]);
            }
            let [attacker, target] = &mut fighters;
            if let (Some(attacker), Some(target)) = (attacker, target) {
                attacker.is_doomed |= duel.is_marked(target.spot, Change::DestroysAttackers);
            }
            for fighter in fighters.into_iter().flatten() {
                if let Some(given) = fighter.gives_up {
                    duel.destroy(&[given]);
                }
                if fighter.is_doomed && duel.is_still_there(&fighter) {
                    duel.destroy(&[fighter.spot]);
                }
            }
        });
    }

    /// A card destroys the monsters that were beaten in this fight before that counts.
    pub fn destroy_beaten_already(&mut self) {
        let beaten = self.fight.as_mut().map(|fight| std::mem::take(&mut fight.beaten));
        for (spot, monster) in beaten.unwrap_or_default() {
            self.put_away(spot, monster.card, Some(monster), Leaving::Destroyed, &[]);
        }
    }

    /// Both monsters are out of the duel, also when they were beaten.
    pub fn remove_fighters(&mut self) {
        let Some(fight) = &mut self.fight else { return };
        let mut beaten = std::mem::take(&mut fight.beaten);
        for fighter in [Some(fight.attacker), fight.target].into_iter().flatten() {
            self.together(|duel| match beaten.iter().position(|(spot, _)| *spot == fighter.spot) {
                Some(place) => {
                    let (spot, monster) = beaten.remove(place);
                    duel.put_away(spot, monster.card, Some(monster), Leaving::Removed, &[]);
                }
                None if duel.is_still_there(&fighter) => duel.take_off_table(fighter.spot, Leaving::Removed, &[]),
                None => {}
            });
        }
    }

    /// The attack going on is worth nothing.
    pub fn void_attack(&mut self) {
        self.change_fight(|fight| fight.attacker.attack = 0);
    }
}
