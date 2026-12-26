use crate::card::{CardId, Kind};
use crate::duel::{Duel, Event, Side};
use crate::effect::{Act, Moment, Use};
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

/// What a card did to a player for a while.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum PlayerMark {
    /// their own monsters go out of the duel instead of cards in a graveyard
    PaysWithMonsters,
    /// monsters they draw with a printed attack of 1500 or more are destroyed
    LosesStrongMonsters,
}

impl Duel {
    /// Lasts for so many more turns after this one.
    pub fn mark_player(&mut self, side: Side, mark: PlayerMark, turns: u8) {
        self[side].marks.push((mark, turns));
    }

    pub fn has_mark(&self, side: Side, mark: PlayerMark) -> bool {
        self[side].marks.iter().any(|&(other, _)| other == mark)
    }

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

    /// Puts the equip card that's being used on its target. Without one it's used up, like a trap that doesn't work.
    pub fn equip(&mut self, by: &Use) {
        let Some(equip) = by.spot.filter(|_| self.is_there(by)) else { return };
        let is_lost = matches!(self.kind(by.card), Kind::Trap(_)) && self.chain.last().is_some_and(|link| self.is_stopped(link));
        let fits = |&monster: &Spot| !is_lost && self.can_equip(equip, monster) && self.allows(Act::Target(monster, by.card));
        match self.target(by).filter(fits) {
            Some(monster) => {
                if let Some(state) = self.state_mut(equip) {
                    state.option = by.option;
                }
                self.attach(equip, monster);
            }
            None => self.use_up(),
        }
    }

    /// The card that's being used goes to the graveyard even if it's one that stays.
    pub fn use_up(&mut self) {
        if let Some(link) = self.chain.last_mut() {
            link.is_used_up = true;
        }
    }

    /// Puts a card on a monster, wherever it was before. What it counts begins anew.
    pub fn attach(&mut self, equip: Spot, monster: Spot) {
        self.untie(equip);
        if let Some(state) = self.state_mut(equip) {
            state.turns = 0;
            state.put_on = Some(monster.side);
        }
        if let Some(equipped) = self.monster_mut(monster) {
            equipped.ties.push(Tie::Equip(equip));
            self.events.push(Event::Equipped { equip, monster });
            self.happened(Moment::Equipped);
        }
    }

    pub fn untie(&mut self, equip: Spot) {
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
        self.is_marked(spot, forbidden)
    }

    pub(crate) fn is_marked(&self, spot: Spot, change: Change) -> bool {
        self.marks(spot).any(|mark| mark.change == change)
    }

    fn marks(&self, spot: Spot) -> impl Iterator<Item = &Mark> {
        let ties = self.monster(spot).into_iter().flat_map(|monster| &monster.ties);
        ties.filter_map(|tie| if let Tie::Mark(mark) = tie { Some(mark) } else { None })
    }

    pub(crate) fn is_doomed(&self, spot: Spot) -> bool {
        self.marks(spot).any(|mark| mark.is_doomed)
    }

    /// The marks that don't last longer than this turn go.
    pub(crate) fn count_down_marks(&mut self) {
        for player in &mut self.players {
            player.marks.retain_mut(|(_, turns)| turns.checked_sub(1).map(|left| *turns = left).is_some());
        }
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
        if !self.is_face_up(spot) {
            self.keep_controller(spot);
        }
        for equip in self.equips(spot).collect::<Vec<_>>() {
            let stays = self.rules_at(equip).and_then(|rules| rules.equip).is_none_or(|rule| rule.sticks) || self.can_equip(equip, spot);
            if !stays || !self.is_face_up(spot) || !self.allows(Act::Carry(spot)) {
                self.destroy(&[equip]);
            }
        }
        let side = self.controller(spot);
        if side == spot.side {
            return false;
        }
        match self[side].free_zone() {
            Some(zone) => self.move_monster(spot, Spot::monster(side, zone)),
            None => self.destroy(&[spot]),
        }
        true
    }

    /// A monster that's turned face down stays with the player an equip card gave it to, and the card has nothing to do
    /// with it any more.
    fn keep_controller(&mut self, spot: Spot) {
        let ties = self.monster(spot).map_or(&[][..], |monster| &monster.ties);
        let given = ties.iter().enumerate().rev().find_map(|(i, tie)| match (tie, self.change_by(tie, spot)) {
            (Tie::Equip(equip), change @ Change::Control(_)) => Some((i, self.card_at(*equip)?.id, change)),
            _ => None,
        });
        let since = self.next_number();
        if let (Some((i, by, change)), Some(monster)) = (given, self.monster_mut(spot)) {
            monster.ties[i] = Tie::Mark(Mark { by, change, turns: None, is_doomed: false, since });
        }
    }

    /// To a free zone of the other player.
    fn move_monster(&mut self, from: Spot, to: Spot) {
        let (Zone::Monster(old), Zone::Monster(new)) = (from.zone, to.zone) else { return };
        self[to.side].monsters[new] = self[from.side].monsters[old].take();
        self.note(Event::ChangedSides { from, to });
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
        self.take_control_for_turns(by, spot, 0);
    }

    /// The same for so many more turns after this one.
    pub fn take_control_for_turns(&mut self, by: &Use, spot: Spot, turns: u8) {
        if let Some(monster) = self.monster_mut(spot) {
            monster.ties.retain(|tie| !matches!(tie, Tie::Mark(mark) if mark.by == by.card.id));
        }
        self.mark_for_turns(by, spot, Change::Control(by.user), turns);
    }
}
