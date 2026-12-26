use crate::card::Card;
use crate::duel::{Player, Side};
use crate::rules::Rules;
use crate::table::{Spot, Zone};
use std::ops::{Index, IndexMut};
use std::sync::OnceLock;

/// A card on the table that does something.
pub(crate) type WithRules = (Spot, &'static Rules);

/// Both players, and which of their cards on the table have rules. That's asked all the time, so it's worked out once and
/// forgotten whenever somebody could have changed something.
#[derive(Clone)]
pub(crate) struct Players {
    both: [Player; 2],
    with_rules: OnceLock<Vec<WithRules>>,
}

impl Players {
    pub fn new(both: [Player; 2]) -> Self {
        Players { both, with_rules: OnceLock::new() }
    }

    pub fn iter(&self) -> impl Iterator<Item = &Player> {
        self.both.iter()
    }

    pub fn iter_mut(&mut self) -> impl Iterator<Item = &mut Player> {
        self.with_rules.take();
        self.both.iter_mut()
    }

    /// The first player's first, and every player's as they lie.
    pub fn with_rules(&self, look: impl Fn(Side, Zone, Card) -> Option<WithRules>) -> &[WithRules] {
        self.with_rules.get_or_init(|| {
            let mut found = Vec::new();
            for (side, player) in [Side::A, Side::B].into_iter().zip(&self.both) {
                let monsters = player.monsters.iter().enumerate();
                let spells = player.spells.iter().enumerate();
                found.extend(monsters.filter_map(|(zone, it)| look(side, Zone::Monster(zone), it.as_ref()?.card)));
                found.extend(spells.filter_map(|(zone, it)| look(side, Zone::Spell(zone), it.as_ref()?.card)));
                found.extend(player.field.iter().filter_map(|it| look(side, Zone::Field, it.card)));
            }
            found
        })
    }
}

impl Index<Side> for Players {
    type Output = Player;
    fn index(&self, side: Side) -> &Player {
        &self.both[side as usize]
    }
}

impl IndexMut<Side> for Players {
    fn index_mut(&mut self, side: Side) -> &mut Player {
        self.with_rules.take();
        &mut self.both[side as usize]
    }
}
