use crate::card::{Attribute, Kind, Race, Stats};
use crate::duel::{Duel, Side};
use crate::effect::Act;
use crate::table::{Spot, Zone};
use crate::ties::Tie;

/// What a card does to a monster. They count one after another, in the order they began.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Change {
    Nothing,
    /// to its attack and defense
    Add(i32, i32),
    /// to its printed attack
    AddBase(i32),
    /// to its attack after everything else, even while other changes are turned around
    AddLast(i32),
    /// this instead of its printed attack, or attack and defense
    BaseAttack(i32),
    Base(i32, i32),
    /// this instead of all the attack it has so far
    Attack(i32),
    /// twice or half the attack it has so far
    DoubleSoFar,
    HalveSoFar,
    /// the other way round, when everything else is counted
    Swap,
    /// half the attack, rounded up, after everything else
    HalveAttack,
    HalveDefense,
    /// it can't attack, or change its position by itself
    NoAttack,
    NoTurning,
    /// whoever attacks it is destroyed when the fight is over
    DestroysAttackers,
    /// it fights for this player
    Control(Side),
    /// this player can give it up as if it were theirs
    TributeFor(Side),
    /// it has this attribute instead
    Attribute(Attribute),
}

/// A monster's attack and defense while they're being worked out.
#[derive(Default)]
struct Worth {
    attack: i32,
    defense: i32,
    more_attack: i32,
    more_defense: i32,
    /// added after everything else
    on_top: (i32, i32),
    is_swapped: bool,
    halvings: u32,
    defense_halvings: u32,
}

impl Worth {
    fn apply(&mut self, change: Change) {
        match change {
            Change::Nothing
            | Change::Control(_)
            | Change::TributeFor(_)
            | Change::Attribute(_)
            | Change::NoAttack
            | Change::NoTurning
            | Change::DestroysAttackers => {}
            Change::Add(attack, defense) => {
                self.more_attack += attack;
                self.more_defense += defense;
            }
            Change::AddBase(attack) => self.attack += attack,
            Change::AddLast(attack) => self.on_top.0 += attack,
            Change::BaseAttack(attack) => self.attack = attack,
            Change::Base(attack, defense) => (self.attack, self.defense) = (attack, defense),
            Change::Attack(attack) => (self.attack, self.more_attack) = (attack, 0),
            Change::DoubleSoFar => self.apply(Change::Attack((self.attack + self.more_attack) * 2)),
            Change::HalveSoFar => self.apply(Change::Attack((self.attack + self.more_attack + 1).div_euclid(2))),
            Change::Swap => self.is_swapped = !self.is_swapped,
            Change::HalveAttack => self.halvings += 1,
            Change::HalveDefense => self.defense_halvings += 1,
        }
    }

    fn total(mut self, is_reversed: bool) -> (u16, u16) {
        if self.is_swapped {
            std::mem::swap(&mut self.attack, &mut self.defense);
        }
        if is_reversed {
            (self.more_attack, self.more_defense) = (-self.more_attack, -self.more_defense);
        }
        let limit = |points: i32| points.clamp(0, u16::MAX as i32) as u16;
        let halve = |points: i32, times| (0..times).fold(points, |points, _| (points + 1) / 2);
        let attack = halve(limit(self.attack + self.more_attack) as i32, self.halvings);
        let defense = halve(limit(self.defense + self.more_defense) as i32, self.defense_halvings);
        // what halves the attack halves both of these
        (limit(attack + halve(self.on_top.0, self.halvings)), limit(defense + halve(self.on_top.1, self.halvings)))
    }
}

impl Duel {
    /// What a monster on the table is worth now, with everything other cards do to it.
    pub fn stats(&self, spot: Spot) -> Stats {
        self.stats_with(spot, &[])
    }

    /// With these on top of everything else.
    pub(crate) fn stats_with(&self, spot: Spot, on_top: &[Change]) -> Stats {
        let Some(monster) = self.monster(spot) else { return Stats::default() };
        let mut stats = self.printed(monster.card);
        if !self.is_face_up(spot) {
            return stats;
        }
        (stats.race, stats.attribute) = self.nature(spot, stats, None);
        let mut worth = Worth { attack: stats.attack as i32, defense: stats.defense as i32, ..Worth::default() };
        if let Some(change) = self.rules(monster.card).own_change.filter(|_| !monster.state.negated) {
            worth.apply(change(self, spot));
        }
        // the field card counts among the marks, in the order they came
        let mut field = None;
        for from in self.working().filter(|&from| self.card_at(from).is_some_and(|card| !self.ignores(spot, card))) {
            let Some(change) = self.rules_at(from).and_then(|rules| rules.change) else { continue };
            let change = change(self, from, spot);
            if from.zone == Zone::Field {
                field = self.state(from).filter(|state| !state.is_no_terrain).map(|state| (state.since, change));
            } else {
                worth.apply(change);
            }
        }
        for tie in &monster.ties {
            if let Tie::Mark(mark) = tie {
                if let Some((_, change)) = field.take_if(|(since, _)| *since < mark.since) {
                    worth.apply(change);
                }
            }
            worth.apply(self.change_by(tie, spot));
        }
        if let Some((_, change)) = field {
            worth.apply(change);
        }
        let sign = if self.is_reversed { -1 } else { 1 };
        for &change in on_top {
            match change {
                Change::Add(attack, defense) => {
                    worth.on_top.0 += sign * attack;
                    worth.on_top.1 += sign * defense;
                }
                other => worth.apply(other),
            }
        }
        (stats.attack, stats.defense) = worth.total(self.is_reversed);
        stats
    }

    /// Until the turn ends, what cards add to a monster is taken away instead and the other way round.
    pub fn reverse_changes(&mut self) {
        self.is_reversed = true;
    }

    /// What an equip card or a mark does to the monster it's on.
    pub(crate) fn change_by(&self, tie: &Tie, spot: Spot) -> Change {
        match *tie {
            Tie::Mark(mark) if matches!(mark.change, Change::Control(_)) => {
                let is_spell = matches!(self.cards.info(mark.by).kind, Kind::Spell(_));
                if is_spell && self.ignores_spells(spot) || !self.allows(Act::Keep(mark.by)) {
                    Change::Nothing
                } else {
                    mark.change
                }
            }
            Tie::Mark(mark) => mark.change,
            Tie::Equip(equip) if self.works(equip) && self.card_at(equip).is_some_and(|card| !self.ignores(spot, card)) => {
                self.rules_at(equip).and_then(|rules| rules.equip).map_or(Change::Nothing, |rule| (rule.change)(self, equip, spot))
            }
            Tie::Card(from) if self.state(from).is_some_and(|state| !state.negated) => {
                self.rules_at(from).and_then(|rules| rules.tied_change).map_or(Change::Nothing, |change| change(self, from, spot))
            }
            _ => Change::Nothing,
        }
    }

    pub fn race(&self, spot: Spot) -> Race {
        self.card_at(spot).map_or(Race::default(), |card| self.nature(spot, self.printed(card), None).0)
    }

    pub fn attribute(&self, spot: Spot) -> Attribute {
        self.card_at(spot).map_or(Attribute::default(), |card| self.nature(spot, self.printed(card), None).1)
    }

    /// Its race if this card weren't on the table.
    pub fn race_without(&self, spot: Spot, without: Spot) -> Race {
        self.card_at(spot).map_or(Race::default(), |card| self.nature(spot, self.printed(card), Some(without)).0)
    }

    /// The race and attribute of a monster. Of the cards that change the race the newest counts.
    fn nature(&self, spot: Spot, printed: Stats, without: Option<Spot>) -> (Race, Attribute) {
        let (mut race, mut attribute) = (printed.race, printed.attribute);
        let Some(monster) = self.monster(spot).filter(|monster| monster.position.is_face_up()) else { return (race, attribute) };
        let mut newest = 0;
        for from in self.working().filter(|&from| Some(from) != without) {
            let made = self.rules_at(from).and_then(|rules| rules.makes).and_then(|makes| makes(self, from, spot));
            let since = self.state(from).map_or(0, |state| state.since);
            if let Some(made) = made.filter(|_| since > newest) {
                (race, newest) = (made, since);
            }
        }
        for tie in monster.ties.iter().filter(|tie| !matches!(tie, Tie::Card(_))) {
            if let Change::Attribute(new) = self.change_by(tie, spot) {
                attribute = new;
            }
        }
        (race, attribute)
    }
}
