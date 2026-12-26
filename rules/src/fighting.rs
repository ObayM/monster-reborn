use crate::card::Card;
use crate::duel::{Duel, Side};
use crate::effect::{Cost, Use, EFFECT};
use crate::table::Spot;
use crate::worth::Change;

/// What's special about how a monster fights, or one with this card on it. The rest is `..PLAIN`.
#[derive(Clone, Copy)]
pub struct Fighting {
    /// whether it can go past the other player's monsters now
    pub directly: fn(&Duel, Spot) -> bool,
    /// whether it can attack the monster at the second spot
    pub can_fight: fn(&Duel, Spot, Spot) -> bool,
    /// it can attack while it lies in defense position
    pub also_from_defense: bool,
    /// what its player pays for every attack: life points or a tribute
    pub cost: Cost,
    /// how many attacks it has in a battle phase
    pub attacks: u8,
    /// the damage goes through a monster in defense position. With the opponent's card on it to its own player
    pub pierces: bool,
    /// what it's worth more or less against this one
    pub against: fn(&Duel, &Fighter, &Fighter) -> Change,
    /// changes who is beaten and what it costs, for itself and the other one
    pub result: fn(&mut Duel, &mut Fighter, &mut Fighter),
    /// what it does once the damage is dealt, without going on the chain
    pub after_damage: fn(&mut Duel, &Fighter, &Fighter),
    /// while it holds a monster, the other player loses what its own player does
    pub shares_damage: bool,
    /// the same just before beaten monsters go to the graveyard
    pub at_the_end: fn(&mut Duel, &Fighter, &Fighter),
    /// what it does when it's all over and it's still there
    pub afterwards: fn(&mut Duel, &Fighter),
}

pub const PLAIN: Fighting = Fighting {
    directly: |_, _| false,
    can_fight: |_, _, _| true,
    also_from_defense: false,
    cost: Cost::Free,
    attacks: 1,
    pierces: false,
    against: |_, _, _| Change::Nothing,
    result: |_, _, _| {},
    after_damage: |_, _, _| {},
    shares_damage: false,
    at_the_end: |_, _, _| {},
    afterwards: |_, _| {},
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
    /// that's from its own attack
    pub hurts_itself: bool,
    /// it's destroyed when the fight is over if it's still there
    pub is_doomed: bool,
    /// a card destroyed in its place
    pub gives_up: Option<Spot>,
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
        let (is_beaten, damage, hurts_itself, is_doomed) = (false, 0, false, false);
        let gives_up = None;
        Some(Fighter { card, spot, is_attacker, attack, defense, is_defending, is_beaten, damage, hurts_itself, is_doomed, gives_up })
    }

    pub fn is_still_there(&self, fighter: &Fighter) -> bool {
        self.card_at(fighter.spot) == Some(fighter.card)
    }

    /// Its own and what the cards on it add.
    pub(crate) fn ways_to_fight(&self, me: &Fighter) -> Vec<&'static Fighting> {
        [&self.rules(me.card).fighting].into_iter().chain(self.fighting_equips(me.spot).map(|(_, how)| how)).collect()
    }

    fn fighting_equips(&self, spot: Spot) -> impl Iterator<Item = (Side, &'static Fighting)> + '_ {
        let working = self.equips(spot).filter(|&equip| self.works(equip));
        working.filter_map(|equip| Some((equip.side, &self.rules_at(equip)?.fighting)))
    }

    /// Whether damage to this player goes through a monster in defense position.
    pub(crate) fn pierces(&self, attacker: &Fighter, hurt: Side) -> bool {
        let is_its_own = hurt != attacker.side();
        is_its_own && self.rules(attacker.card).fighting.pierces
            || self.fighting_equips(attacker.spot).any(|(side, how)| how.pierces && side != hurt)
    }

    /// Fills in what a monster is worth against the other one.
    pub(crate) fn measure(&self, me: &mut Fighter, other: Option<&Fighter>) {
        let ways = self.ways_to_fight(me);
        let changes: Vec<Change> = other.map_or(Vec::new(), |other| ways.iter().map(|how| (how.against)(self, me, other)).collect());
        let stats = self.stats_with(me.spot, &changes);
        (me.attack, me.defense, me.is_defending) = (stats.attack, stats.defense, self.is_defending(me.spot));
    }
}
