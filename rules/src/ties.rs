use crate::card::{Card, Kind};
use crate::duel::{Duel, Event, Monster, Side, SpellCard};
use crate::effect::{Moment, Use};
use crate::marks::Mark;
use crate::rules::Act;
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

    pub(crate) fn every_monster(&mut self) -> impl Iterator<Item = &mut Monster> {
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

    pub(crate) fn is_held_down(&self, spot: Spot) -> bool {
        let holds = |tie: &Tie| matches!(*tie, Tie::Hold(from) if !self.is_negated(from));
        self.monster(spot).is_some_and(|monster| monster.ties.iter().any(holds))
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
