//! What cards did to monsters and players that stays without them.
use crate::card::{Card, CardId};
use crate::duel::{Duel, Phase, Side};
use crate::effect::Use;
use crate::rules::Act;
use crate::table::Spot;
use crate::ties::Tie;
use crate::worth::Change;

/// What a card did to a monster and that stays without the card.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct Mark {
    /// the card that did it
    pub by: CardId,
    pub change: Change,
    /// how many more turns after this one, None for as long as the monster is out
    pub turns: Option<u8>,
    /// the monster is destroyed at the end of this phase
    pub doom: Option<Phase>,
    /// it goes as soon as the battle phase is over
    pub only_in_battle: bool,
    /// like `State::since`
    pub since: u32,
}

/// What a card did to a player for a while.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum PlayerMark {
    /// their own monsters go out of the duel instead of cards in a graveyard
    PaysWithMonsters,
    /// monsters they draw with a printed attack of 1500 or more are destroyed
    LosesStrongMonsters,
    /// their monsters can't change position by themselves
    NoTurning,
    /// they lose neither monsters nor life points in battle
    SafeInBattle,
    /// they can't summon a monster, only set it
    NoSummons,
    /// they can't have a battle phase
    NoBattle,
    /// they can have another battle phase
    OneMoreBattle,
    /// they took this card from the other player's graveyard. It hurts them when they use it, and goes back when the turn ends
    Stole(Card),
}

impl Duel {
    /// Lasts for so many more turns after this one.
    pub fn mark_player(&mut self, side: Side, mark: PlayerMark, turns: u8) {
        self[side].marks.push((mark, turns));
    }

    pub fn has_mark(&self, side: Side, mark: PlayerMark) -> bool {
        self[side].marks.iter().any(|&(other, _)| other == mark)
    }

    /// Whether there was such a mark.
    pub(crate) fn take_mark(&mut self, side: Side, mark: PlayerMark) -> bool {
        let marks = &mut self[side].marks;
        let count = marks.len();
        marks.retain(|&(other, _)| other != mark);
        marks.len() < count
    }

    /// The effect of this card stays on the monster until the turn ends.
    pub fn mark(&mut self, by: &Use, spot: Spot, change: Change) {
        self.leave_mark(by, spot, change, Some(0), None);
    }

    /// The effect of this card stays on the monster for as long as it's out.
    pub fn mark_for_good(&mut self, by: &Use, spot: Spot, change: Change) {
        self.leave_mark(by, spot, change, None, None);
    }

    /// The effect of this card stays on the monster for so many more turns after this one.
    pub fn mark_for_turns(&mut self, by: &Use, spot: Spot, change: Change, turns: u8) {
        self.leave_mark(by, spot, change, Some(turns), None);
    }

    /// The effect of this card stays on the monster until the turn ends and it's destroyed.
    pub fn mark_and_doom(&mut self, by: &Use, spot: Spot, change: Change) {
        self.leave_mark(by, spot, change, Some(0), Some(Phase::End));
    }

    /// The monster is destroyed when the battle phase ends.
    pub fn doom_after_battle(&mut self, by: &Use, spot: Spot) {
        self.leave_mark(by, spot, Change::Nothing, Some(0), Some(Phase::Battle));
    }

    /// The monster is destroyed after so many turns of whoever has it, or sooner if that's settled already.
    pub fn doom_after_turns(&mut self, spot: Spot, turns: u8) {
        if let Some(monster) = self.monster_mut(spot) {
            monster.turns_left = Some(monster.turns_left.map_or(turns, |left| left.min(turns)));
        }
    }

    fn leave_mark(&mut self, by: &Use, spot: Spot, change: Change, turns: Option<u8>, doom: Option<Phase>) {
        if self.ignores(spot, by.card) {
            return;
        }
        if self.is_out_of_reach(spot) && !matches!(change, Change::Control(_)) {
            return;
        }
        let since = self.next_number();
        if let Some(monster) = self.monster_mut(spot) {
            monster.ties.push(Tie::Mark(Mark { by: by.card.id, change, turns, doom, only_in_battle: false, since }));
        }
    }

    /// Whether something that was done to the monster forbids this.
    pub(crate) fn marks_forbid(&self, act: Act) -> bool {
        let (spot, forbidden) = match act {
            Act::Attack(spot) => (spot, Change::NoAttack),
            Act::NormalSummon(side) | Act::SpecialSummon(side) | Act::SummonToken(side) => {
                return self.has_mark(side, PlayerMark::NoSummons);
            }
            Act::ChangePosition(spot) if self.has_mark(spot.side, PlayerMark::NoTurning) => return true,
            Act::ChangePosition(spot) => (spot, Change::NoTurning),
            Act::UseZone(zone) => return self.is_kept_free(zone),
            Act::BattleDamage(side) => return self.has_mark(side, PlayerMark::SafeInBattle),
            _ => return false,
        };
        self.is_marked(spot, forbidden) || forbidden == Change::NoAttack && self.is_held_down(spot)
    }

    pub(crate) fn is_marked(&self, spot: Spot, change: Change) -> bool {
        self.marks(spot).any(|mark| mark.change == change)
    }

    /// Whether a card with this name left something on the monster.
    pub fn is_marked_by(&self, spot: Spot, name: &str) -> bool {
        self.marks(spot).any(|mark| self.cards.info(mark.by).name == name)
    }

    fn marks(&self, spot: Spot) -> impl Iterator<Item = &Mark> {
        let ties = self.monster(spot).into_iter().flat_map(|monster| &monster.ties);
        ties.filter_map(|tie| if let Tie::Mark(mark) = tie { Some(mark) } else { None })
    }

    /// Whether it's destroyed at the end of the current phase.
    pub(crate) fn is_doomed(&self, spot: Spot) -> bool {
        self.marks(spot).any(|mark| mark.doom == Some(self.phase))
    }

    /// One turn less for the monster here. Whether that was the last one.
    pub(crate) fn has_no_turns_left(&mut self, spot: Spot) -> bool {
        if self.phase != Phase::End || spot.side != self.active {
            return false;
        }
        let Some(monster) = self.monster_mut(spot) else { return false };
        monster.turns_left = monster.turns_left.map(|left| left - 1);
        let is_over = monster.turns_left.take_if(|left| *left == 0).is_some();
        is_over && !self.is_turn_skipped
    }

    /// The marks that don't last longer than this turn go.
    pub(crate) fn count_down_marks(&mut self) {
        let goes_on = |turns: &mut u8| turns.checked_sub(1).map(|left| *turns = left).is_some();
        for player in self.players.iter_mut() {
            player.marks.retain_mut(|(_, turns)| goes_on(turns));
        }
        for monster in self.every_monster() {
            monster.ties.retain_mut(|tie| match tie {
                Tie::Mark(Mark { turns: Some(turns), .. }) => goes_on(turns),
                _ => true,
            });
        }
    }

    pub(crate) fn drop_battle_marks(&mut self) {
        self.every_monster().for_each(|monster| monster.ties.retain(|tie| !matches!(tie, Tie::Mark(mark) if mark.only_in_battle)));
    }

    pub(crate) fn forget_marks(&mut self, by: &Use, spot: Spot) {
        if let Some(monster) = self.monster_mut(spot) {
            monster.ties.retain(|tie| !matches!(tie, Tie::Mark(mark) if mark.by == by.card.id));
        }
    }
}
