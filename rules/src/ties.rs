use crate::card::{Card, CardId, Kind};
use crate::duel::{Duel, Event, Monster, Phase, Side, SpellCard};
use crate::effect::{Act, Moment, Use};
use crate::table::{Spot, State, Zone};
use crate::worth::Change;

/// Something that hangs on a monster.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Tie {
    /// the place of an equip card
    Equip(Spot),
    /// the place of a card that keeps this monster from attacking
    Hold(Spot),
    /// the place of a spell or trap that works on it without being an equip card
    Card(Spot),
    Mark(Mark),
    /// a card this monster has something to do with later
    Remembered(Card),
}

impl Tie {
    /// The place of the card it needs, if any.
    fn needs(self) -> Option<Spot> {
        match self {
            Tie::Equip(spot) | Tie::Hold(spot) | Tie::Card(spot) => Some(spot),
            Tie::Mark(_) | Tie::Remembered(_) => None,
        }
    }
}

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
        let is_lost = matches!(self.kind(by.card), Kind::Trap(_)) && self.is_stopped_now();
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

    /// Lays a card from wherever it is face up among this player's spells and puts it on a monster. Without room
    /// nothing happens. What was on it as a monster stays on it.
    pub fn put_on(&mut self, by: &Use, card: Card, monster: Spot) -> bool {
        let Some(zone) = self[by.user].spells.iter().position(Option::is_none) else { return false };
        let mut ties = Vec::new();
        if let Some(Zone::Monster(old)) = by.spot.filter(|&spot| self.card_at(spot) == Some(card)).map(|spot| spot.zone) {
            ties = self[by.user].monsters[old].take().map_or(ties, |monster| monster.ties);
        } else if !self.leave_pile(card) {
            return false;
        }
        let state = State { laid_by: Some(by.card), ..self.new_state() };
        self[by.user].spells[zone] = Some(SpellCard { card, face_up: true, ready: false, state });
        let own = Spot { side: by.user, zone: Zone::Spell(zone) };
        self.attach(own, monster);
        for from in ties.into_iter().filter_map(Tie::needs) {
            if let Some(state) = self.state_mut(from) {
                state.tied_to = Some(own);
            }
        }
        true
    }

    /// Takes a monster off the table onto the card being used, which needs room for it among the spells. It stays
    /// face down if it was.
    pub fn absorb(&mut self, by: &Use, monster: Spot) {
        let Some(own) = by.spot.filter(|_| self.is_there(by)) else { return };
        let Some(zone) = self[by.user].spells.iter().position(Option::is_none) else { return };
        let Some(taken) = self.monster(monster).filter(|_| !self.is_out_of_reach(monster)).cloned() else { return };
        self.together(|duel| {
            duel.untie(monster);
            if let Zone::Monster(old) = monster.zone {
                duel[monster.side].monsters[old] = None;
            }
            for tie in &taken.ties {
                if let Tie::Equip(equip) = *tie {
                    duel.destroy(&[equip]);
                }
            }
            let state = State { laid_by: Some(by.card), ..duel.new_state() };
            let face_up = taken.position.is_face_up();
            duel[by.user].spells[zone] = Some(SpellCard { card: taken.card, face_up, ready: false, state });
            duel.attach(Spot { side: by.user, zone: Zone::Spell(zone) }, own);
        });
    }

    /// The monster that was taken onto this one.
    pub fn absorbed(&self, monster: Spot) -> Option<Spot> {
        let card = self.card_at(monster)?;
        let was_taken =
            |&equip: &Spot| self.is_monster_on_another(equip) && self.state(equip).is_some_and(|state| state.laid_by == Some(card));
        self.equips(monster).find(was_taken)
    }

    /// The card that lay here is gone.
    pub fn untie(&mut self, from: Spot) {
        self.spare(from, Vec::new());
        self.every_monster().for_each(|monster| monster.ties.retain(|tie| tie.needs() != Some(from)));
    }

    /// The card in this place leaves these alone until they go back to a hand or a deck, or out of the duel. No others.
    pub fn spare(&mut self, from: Spot, cards: Vec<Card>) {
        self.spared.retain(|&(place, _)| place != from);
        self.spared.extend(cards.into_iter().map(|card| (from, card)));
    }

    pub fn is_spared(&self, from: Spot, card: Card) -> bool {
        self.spared.contains(&(from, card))
    }

    pub(crate) fn forget_spared(&mut self, card: Card) {
        self.spared.retain(|&(_, spared)| spared != card);
    }

    fn every_monster(&mut self) -> impl Iterator<Item = &mut Monster> {
        self.players.iter_mut().flat_map(|player| player.monsters.iter_mut().flatten())
    }

    /// The card being used works on this one from now on.
    pub fn tie(&mut self, by: &Use, spot: Spot) {
        let Some(from) = by.spot.filter(|_| self.is_there(by)) else { return };
        if let Some(monster) = self.monster_mut(spot) {
            monster.ties.push(Tie::Card(from));
        } else if let Some(state) = self.state_mut(from) {
            state.tied_to = Some(spot);
        }
    }

    pub fn is_tied(&self, from: Spot, monster: Spot) -> bool {
        self.monster(monster).is_some_and(|monster| monster.ties.contains(&Tie::Card(from)))
    }

    /// The monster the card in this place works on.
    pub fn tied(&self, from: Spot) -> Option<Spot> {
        let is_from = |tie: &Tie| matches!(*tie, Tie::Card(card) | Tie::Hold(card) if card == from);
        self.monsters().find(|&spot| self.monster(spot).is_some_and(|monster| monster.ties.iter().any(is_from)))
    }

    /// This monster can't attack while the one being used is out.
    pub fn hold_down(&mut self, by: &Use, spot: Spot) {
        let Some(from) = by.spot.filter(|&from| self.card_at(from).is_some()) else { return };
        if let Some(monster) = self.monster_mut(spot) {
            monster.ties.push(Tie::Hold(from));
        }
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

    pub fn remember(&mut self, spot: Spot, card: Card) {
        if let Some(monster) = self.monster_mut(spot) {
            monster.ties.push(Tie::Remembered(card));
        }
    }

    /// The first card this monster remembers.
    pub fn remembered(&self, spot: Spot) -> Option<Card> {
        self.monster(spot)?.ties.iter().find_map(|tie| if let Tie::Remembered(card) = tie { Some(*card) } else { None })
    }

    pub fn forget(&mut self, spot: Spot, card: Card) {
        if let Some(monster) = self.monster_mut(spot) {
            if let Some(place) = monster.ties.iter().position(|&tie| tie == Tie::Remembered(card)) {
                monster.ties.remove(place);
            }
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

    fn is_held_down(&self, spot: Spot) -> bool {
        let holds = |tie: &Tie| matches!(*tie, Tie::Hold(from) if !self.is_negated(from));
        self.monster(spot).is_some_and(|monster| monster.ties.iter().any(holds))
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
        for player in &mut self.players {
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

    /// Equips stay only on a face-up monster they fit, and every monster lies with the player it fights for. Whether
    /// something had to be done.
    pub(crate) fn settle_monster(&mut self, spot: Spot) -> bool {
        let equips: Vec<Spot> = self.equips(spot).collect();
        if !self.is_face_up(spot) {
            self.keep_controller(spot);
        }
        for equip in equips {
            let stays = self.rules_at(equip).and_then(|rules| rules.equip).is_none_or(|rule| rule.sticks) || self.can_equip(equip, spot);
            if !stays || !self.is_face_up(spot) || !self.allows(Act::Carry(spot)) {
                self.destroy(&[equip]);
            }
        }
        let side = self.controller(spot);
        if side == spot.side {
            return false;
        }
        match self.free_zone(side) {
            Some(zone) => self.move_monster(spot, Spot::monster(side, zone)),
            None => self.destroy(&[spot]),
        }
        true
    }

    /// A monster that's turned face down stays with the player an equip card gave it to, even without the card.
    fn keep_controller(&mut self, spot: Spot) {
        let ties = self.monster(spot).map_or(&[][..], |monster| &monster.ties);
        let given = ties.iter().enumerate().rev().find_map(|(i, tie)| match (tie, self.change_by(tie, spot)) {
            (Tie::Equip(equip), change @ Change::Control(_)) => Some((i, self.card_at(*equip)?.id, change)),
            _ => None,
        });
        let since = self.next_number();
        if let (Some((i, by, change)), Some(monster)) = (given, self.monster_mut(spot)) {
            monster.ties[i] = Tie::Mark(Mark { by, change, turns: None, doom: None, only_in_battle: false, since });
        }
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
        self.forget_marks(by, spot);
        self.mark_for_turns(by, spot, Change::Control(by.user), turns);
    }

    /// The player who uses this card gets the monster right now, until the battle phase ends. Where it lies then.
    pub fn take_for_battle(&mut self, by: &Use, spot: Spot) -> Option<Spot> {
        let to = Spot::monster(by.user, self.free_zone(by.user)?);
        self.mark(by, spot, Change::Control(by.user));
        if let Some(Tie::Mark(mark)) = self.monster_mut(spot)?.ties.last_mut() {
            mark.only_in_battle = true;
        }
        self.move_monster(spot, to);
        Some(to)
    }

    /// The monster goes to a free zone of the other player for good.
    pub fn give_away(&mut self, by: &Use, from: Spot, to: Spot) {
        self.mark_for_good(by, from, Change::Control(to.side));
        if !self.is_out_of_reach(from) {
            self.move_monster(from, to);
        }
    }

    /// Two monsters change sides for good.
    pub fn swap_monsters(&mut self, by: &Use, a: Spot, b: Spot) {
        for (spot, side) in [(a, b.side), (b, a.side)] {
            self.forget_marks(by, spot);
            self.mark_for_good(by, spot, Change::Control(side));
        }
        let (Zone::Monster(first), Zone::Monster(second)) = (a.zone, b.zone) else { return };
        let monster = self[a.side].monsters[first].take();
        self[a.side].monsters[first] = std::mem::replace(&mut self[b.side].monsters[second], monster);
        self.moved(&[(a, b), (b, a)]);
    }

    fn forget_marks(&mut self, by: &Use, spot: Spot) {
        if let Some(monster) = self.monster_mut(spot) {
            monster.ties.retain(|tie| !matches!(tie, Tie::Mark(mark) if mark.by == by.card.id));
        }
    }

    fn move_monster(&mut self, from: Spot, to: Spot) {
        let (Zone::Monster(old), Zone::Monster(new)) = (from.zone, to.zone) else { return };
        self[to.side].monsters[new] = self[from.side].monsters[old].take();
        self.moved(&[(from, to)]);
    }

    /// Monsters lie somewhere else now: what holds on to others from there goes with them.
    fn moved(&mut self, moves: &[(Spot, Spot)]) {
        for monster in self.every_monster() {
            for tie in &mut monster.ties {
                if let Tie::Hold(from) | Tie::Card(from) = tie {
                    *from = moves.iter().find(|(old, _)| old == from).map_or(*from, |&(_, new)| new);
                }
            }
        }
        for &(from, to) in moves {
            if let Some(monster) = self.monster_mut(to) {
                monster.position_locked = false;
            }
            self.note(Event::ChangedSides { from, to });
        }
    }
}
