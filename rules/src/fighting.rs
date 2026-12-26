use crate::card::Card;
use crate::duel::{Duel, Side};
use crate::effect::{Cost, Use, EFFECT};
use crate::table::Spot;
use crate::worth::Change;

/// What's special about how a monster fights. The rest is `..PLAIN`.
#[derive(Clone, Copy)]
pub struct Fighting {
    /// whether it can go past the other player's monsters now
    pub directly: fn(&Duel, Spot) -> bool,
    /// whether it can attack the monster at the second spot
    pub can_fight: fn(&Duel, Spot, Spot) -> bool,
    /// what its player pays for every attack: life points or a tribute
    pub cost: Cost,
    /// how many attacks it has in a battle phase
    pub attacks: u8,
    /// the damage goes through a monster in defense position
    pub pierces: bool,
    /// what it's worth more or less against this one
    pub against: fn(&Duel, &Fighter, &Fighter) -> Change,
    /// changes who is beaten and what it costs, for itself and the other one
    pub result: fn(&mut Duel, &mut Fighter, &mut Fighter),
    /// what it does once the damage is dealt, without going on the chain
    pub after_damage: fn(&mut Duel, &Fighter, &Fighter),
    /// the same just before beaten monsters go to the graveyard
    pub at_the_end: fn(&mut Duel, &Fighter, &Fighter),
}

pub const PLAIN: Fighting = Fighting {
    directly: |_, _| false,
    can_fight: |_, _, _| true,
    cost: Cost::Free,
    attacks: 1,
    pierces: false,
    against: |_, _, _| Change::Nothing,
    result: |_, _, _| {},
    after_damage: |_, _, _| {},
    at_the_end: |_, _, _| {},
};

/// One of the two monsters in a fight.
#[derive(Clone, Copy, Debug)]
pub struct Fighter {
    pub card: Card,
    pub spot: Spot,
    pub is_attacker: bool,
    /// these three from when both are compared
    pub attack: u16,
    pub defense: u16,
    pub is_defending: bool,
    pub is_beaten: bool,
    /// what its player loses
    pub damage: u16,
    /// it's destroyed when the fight is over if it's still there
    pub is_doomed: bool,
}

impl Fighter {
    pub fn side(&self) -> Side {
        self.spot.side
    }

    /// What counts when it's attacked.
    pub(crate) fn opposing(&self) -> u16 {
        if self.is_defending {
            self.defense
        } else {
            self.attack
        }
    }

    /// For the marks it leaves.
    pub fn as_use(&self) -> Use {
        Use::new(self.card, self.side(), Some(self.spot), &EFFECT)
    }
}

impl Duel {
    pub(crate) fn fighter(&self, spot: Spot, is_attacker: bool) -> Option<Fighter> {
        let card = self.card_at(spot)?;
        let (attack, defense, is_defending) = (0, 0, false);
        Some(Fighter { card, spot, is_attacker, attack, defense, is_defending, is_beaten: false, damage: 0, is_doomed: false })
    }

    pub fn is_still_there(&self, fighter: &Fighter) -> bool {
        self.card_at(fighter.spot) == Some(fighter.card)
    }

    /// Fills in what a monster is worth against the other one.
    pub(crate) fn measure(&self, me: &mut Fighter, other: Option<&Fighter>) {
        let change = other.map_or(Change::Nothing, |other| (self.rules(me.card).fighting.against)(self, me, other));
        let stats = self.stats_with(me.spot, change);
        (me.attack, me.defense, me.is_defending) = (stats.attack, stats.defense, self.is_defending(me.spot));
    }
}
