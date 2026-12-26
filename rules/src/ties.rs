use crate::card::CardId;
use crate::duel::{Duel, Event, Side};
use crate::effect::{Act, Use};
use crate::table::{Spot, Zone};
use crate::worth::Change;

/// Something that hangs on a monster.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Tie {
    /// the place of an equip card
    Equip(Spot),
    Mark(Mark),
}

/// What a card did to a monster and that stays without the card.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct Mark {
    /// the card that did it
    pub by: CardId,
    pub change: Change,
    /// how many more turns after this one, None for as long as the monster is out
    pub turns: Option<u8>,
    /// the monster is destroyed when the turn ends
    pub is_doomed: bool,
    /// like `State::since`
    pub since: u32,
}

impl Duel {
    pub fn can_equip(&self, equip: Spot, monster: Spot) -> bool {
        let rule = self.rules_at(equip).and_then(|rules| rules.equip);
        self.monster(monster).is_some() && self.is_face_up(monster) && rule.is_some_and(|rule| (rule.fits)(self, equip, monster))
    }

    /// The monster this card is equipped to.
    pub fn equipped(&self, equip: Spot) -> Option<Spot> {
        self.monsters().find(|&spot| self.monster(spot).is_some_and(|monster| monster.ties.contains(&Tie::Equip(equip))))
    }

    /// The cards equipped to this monster, the oldest first.
    pub fn equips(&self, monster: Spot) -> impl Iterator<Item = Spot> + '_ {
        let ties = self.monster(monster).into_iter().flat_map(|monster| &monster.ties);
        ties.filter_map(|tie| if let Tie::Equip(equip) = tie { Some(*equip) } else { None })
    }

    /// Puts the equip card that's being used on its target. Without one it's used up.
    pub fn equip(&mut self, by: &Use) {
        let Some(equip) = by.spot.filter(|_| self.is_there(by)) else { return };
        match self.target(by).filter(|&monster| self.can_equip(equip, monster)) {
            Some(monster) => {
                if let Some(equipped) = self.monster_mut(monster) {
                    equipped.ties.push(Tie::Equip(equip));
                    self.events.push(Event::Equipped { equip, monster });
                }
            }
            None => {
                if let Some(link) = self.chain.last_mut() {
                    link.is_used_up = true;
                }
            }
        }
    }

    pub(crate) fn untie(&mut self, equip: Spot) {
        for monster in self.players.iter_mut().flat_map(|player| player.monsters.iter_mut().flatten()) {
            monster.ties.retain(|&tie| tie != Tie::Equip(equip));
        }
    }

    /// The effect of this card stays on the monster until the turn ends.
    pub fn mark(&mut self, by: &Use, spot: Spot, change: Change) {
        self.leave_mark(by, spot, change, Some(0), false);
    }

    /// The effect of this card stays on the monster for as long as it's out.
    pub fn mark_for_good(&mut self, by: &Use, spot: Spot, change: Change) {
        self.leave_mark(by, spot, change, None, false);
    }

    /// The effect of this card stays on the monster for so many more turns after this one.
    pub fn mark_for_turns(&mut self, by: &Use, spot: Spot, change: Change, turns: u8) {
        self.leave_mark(by, spot, change, Some(turns), false);
    }

    /// The effect of this card stays on the monster until the turn ends and it's destroyed.
    pub fn mark_and_doom(&mut self, by: &Use, spot: Spot, change: Change) {
        self.leave_mark(by, spot, change, Some(0), true);
    }

    fn leave_mark(&mut self, by: &Use, spot: Spot, change: Change, turns: Option<u8>, is_doomed: bool) {
        let since = self.next_number();
        if let Some(monster) = self.monster_mut(spot) {
            monster.ties.push(Tie::Mark(Mark { by: by.card.id, change, turns, is_doomed, since }));
        }
    }

    /// Whether something that was done to the monster forbids this.
    pub(crate) fn marks_forbid(&self, act: Act) -> bool {
        let (spot, forbidden) = match act {
            Act::Attack(spot) => (spot, Change::NoAttack),
            Act::ChangePosition(spot) => (spot, Change::NoTurning),
            _ => return false,
        };
        self.monster(spot).is_some_and(|monster| monster.ties.iter().any(|tie| matches!(tie, Tie::Mark(mark) if mark.change == forbidden)))
    }

    pub(crate) fn is_doomed(&self, spot: Spot) -> bool {
        self.monster(spot).is_some_and(|monster| monster.ties.iter().any(|tie| matches!(tie, Tie::Mark(mark) if mark.is_doomed)))
    }

    /// The marks that don't last longer than this turn go.
    pub(crate) fn count_down_marks(&mut self) {
        for monster in self.players.iter_mut().flat_map(|player| player.monsters.iter_mut().flatten()) {
            monster.ties.retain_mut(|tie| match tie {
                Tie::Mark(Mark { turns: Some(turns), .. }) => turns.checked_sub(1).map(|left| *turns = left).is_some(),
                _ => true,
            });
        }
    }

    /// Equips stay only on a face-up monster they fit, and every monster lies with the player it fights for. Whether
    /// something had to be done.
    pub(crate) fn settle_monster(&mut self, spot: Spot) -> bool {
        let Some(monster) = self.monster(spot) else { return false };
        let is_face_up = monster.position.is_face_up();
        for equip in self.equips(spot).collect::<Vec<_>>() {
            let sticks = is_face_up && self.rules_at(equip).and_then(|rules| rules.equip).is_some_and(|rule| rule.sticks);
            if !sticks && !self.can_equip(equip, spot) {
                self.destroy(&[equip]);
            }
        }
        let side = self.controller(spot);
        if side == spot.side {
            return false;
        }
        match self[side].free_zone() {
            Some(zone) => {
                let monster = self[spot.side].monsters.iter_mut().enumerate().find(|(i, _)| Zone::Monster(*i) == spot.zone);
                let monster = monster.and_then(|(_, monster)| monster.take());
                self[side].monsters[zone] = monster;
                self.events.push(Event::ChangedSides { from: spot, to: Spot::monster(side, zone) });
            }
            None => self.destroy(&[spot]),
        }
        true
    }

    /// The player this monster fights for.
    fn controller(&self, spot: Spot) -> Side {
        let Some(monster) = self.monster(spot) else { return spot.side };
        monster.ties.iter().fold(monster.home, |side, tie| match self.change_by(tie, spot) {
            Change::Control(side) => side,
            _ => side,
        })
    }

    /// The player who uses this card gets the monster until the turn ends.
    pub fn take_control(&mut self, by: &Use, spot: Spot) {
        if let Some(monster) = self.monster_mut(spot) {
            monster.ties.retain(|tie| !matches!(tie, Tie::Mark(mark) if mark.by == by.card.id));
        }
        self.mark(by, spot, Change::Control(by.user));
    }
}
