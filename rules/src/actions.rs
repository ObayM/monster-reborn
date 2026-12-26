use crate::card::{Card, Kind, Stats};
use crate::duel::{Duel, Event, Monster, Position, Side, ZONES};
use crate::effect::{Act, How, Moment, On, Use};
use crate::question::{Ask, Choice};
use crate::table::{Spot, Zone};
use crate::ties::Tie;
use crate::worth::Change;

/// What cards do to the duel.
impl Duel {
    /// Damage by a card, not in battle.
    pub fn damage(&mut self, side: Side, amount: u16) {
        if amount > 0 {
            self.lose_life(side, amount);
            self.happened(Moment::Damage(side));
        }
    }

    pub fn gain_life(&mut self, side: Side, amount: u16) {
        if amount > 0 {
            self[side].life = self[side].life.saturating_add(amount);
            self.note(Event::GainedLife { side, amount });
            self.happened(Moment::GainedLife(side));
        }
    }

    /// A number below the limit: a die is `roll(6) + 1`, a coin `roll(2)` with 0 for heads.
    pub fn roll(&mut self, limit: usize) -> usize {
        let value = self.random.roll(limit);
        self.events.push(Event::Rolled { limit, value });
        value
    }

    /// Lets a player take a monster that fits from their deck.
    pub fn search_deck(&mut self, by: &Use, fits: impl Fn(Stats) -> bool) {
        let found = self.monsters_in_deck(by.user, fits);
        if found.is_empty() {
            return self.shuffle_deck(by.user);
        }
        self.ask_card(by.user, by, found, |duel, by, card| {
            duel.deck_to_hand(by.user, card);
            duel.shuffle_deck(by.user);
        });
    }

    /// Lets a player summon a monster that fits from their deck, in attack position.
    pub fn summon_from_deck(&mut self, by: &Use, fits: impl Fn(Stats) -> bool) {
        let mut found = self.monsters_in_deck(by.user, fits);
        found.retain(|&card| self.is_summonable(by.user, card));
        if found.is_empty() || !self.can_special_summon(by.user) {
            return;
        }
        self.ask_yes_or_no(by.user, by, move |duel, by, yes| {
            if yes {
                duel.ask_card(by.user, by, found.clone(), |duel, by, card| {
                    duel.special_summon(by.user, card, Position::Attack);
                    duel.shuffle_deck(by.user);
                });
            }
        });
    }

    fn monsters_in_deck(&self, side: Side, fits: impl Fn(Stats) -> bool) -> Vec<Card> {
        let fits = |&card: &Card| matches!(self.kind(card), Kind::Monster(stats) if fits(stats));
        self[side].deck.iter().copied().filter(fits).collect()
    }

    /// Brings a monster back to this player's side, in the position they pick.
    pub fn revive(&mut self, by: &Use, card: Card) {
        if self.is_in_graveyard(card) {
            self.ask_to_summon(by.user, by, card, Position::Defense);
        }
    }

    /// Has a player pick attack or this position for a monster, and summons it if there's room.
    pub fn ask_to_summon(&mut self, side: Side, by: &Use, card: Card, other: Position) {
        if self.free_zone(side).is_some() {
            self.ask_position(side, by, card, other, move |duel, _, position| duel.special_summon(side, card, position));
        }
    }

    /// The same for a monster from the deck, which is shuffled then.
    pub fn ask_to_summon_from_deck(&mut self, by: &Use, card: Card) {
        self.ask_position(by.user, by, card, Position::Defense, move |duel, by, position| {
            duel.special_summon(by.user, card, position);
            duel.shuffle_deck(by.user);
        });
    }

    /// Whether there's room and nothing forbids it.
    pub fn can_special_summon(&self, side: Side) -> bool {
        self.free_zone(side).is_some() && self.allows(Act::SpecialSummon(side))
    }

    /// The monsters in a player's own graveyard that can come back to them.
    pub fn own_revivable(&self, side: Side) -> Vec<Card> {
        self[side].graveyard.iter().copied().filter(|&card| self.is_revivable(side, card)).collect()
    }

    /// Summons a monster from the hand, the deck or a pile, if there's room.
    pub fn special_summon(&mut self, side: Side, card: Card, position: Position) {
        let Some(zone) = self.free_zone(side) else { return };
        let was_revived = self.is_in_graveyard(card);
        if self.leave_pile(card) {
            self.put_monster(Spot::monster(side, zone), card, position, How::Special, was_revived);
        }
    }

    /// Summons a new token with this name, if there's room.
    pub fn summon_token(&mut self, side: Side, name: &str, position: Position) {
        let (Some(zone), Some(id)) = (self[side].free_zone(), self.cards.ids().find(|&id| self.cards.info(id).name == name)) else { return };
        let serial = self[side].last_serial.wrapping_add(2);
        self[side].last_serial = serial;
        self.put_monster(Spot::monster(side, zone), Card { serial, id, owner: side }, position, How::Special, false);
    }

    pub(crate) fn put_monster(&mut self, spot: Spot, card: Card, position: Position, how: How, was_revived: bool) {
        let Zone::Monster(zone) = spot.zone else { return };
        let position = if position.is_face_up() || self.allows(Act::FaceDown) { position } else { position.face_up() };
        let state = self.new_state();
        let is_special = how == How::Special;
        let monster = Monster {
            card,
            position,
            home: spot.side,
            was_special_summoned: is_special,
            was_revived,
            was_summoned_now: !is_special,
            position_locked: true,
            has_attacked: false,
            more_attacks: 0,
            ties: Vec::new(),
            state,
        };
        self[spot.side].monsters[zone] = Some(monster);
        self[spot.side].got_monster |= is_special;
        if position == Position::Set {
            self.note(Event::Set { spot, card });
            self.happened(Moment::Set(spot));
        } else {
            self.summoned(spot, how);
        }
    }

    /// A monster lies face up now, however it was summoned.
    pub(crate) fn summoned(&mut self, spot: Spot, how: How) {
        let Some(card) = self.card_at(spot) else { return };
        self[spot.side].got_monster = true;
        self.note(Event::Summoned { spot, card, how });
        if self.card_at(spot) != Some(card) {
            return;
        }
        self.happened(Moment::Summoned { spot, card, how });
        if how != How::Special {
            self.trigger(On::NormalSummoned, card, spot.side, Some(spot));
        }
        self.trigger(On::Summoned, card, spot.side, Some(spot));
    }

    /// Turns monsters up as they lie, and their flip effects start.
    pub fn flip_up(&mut self, spots: &[Spot]) {
        let effects = self.flip_effects(spots);
        spots.iter().for_each(|&spot| self.turn_up_as_it_lies(spot));
        effects.into_iter().for_each(|by| self.start(by));
    }

    /// The same for one monster, which goes to attack position.
    pub fn flip_to_attack(&mut self, spot: Spot) {
        let effects = self.flip_effects(&[spot]);
        self.switch_to(spot, Position::Attack);
        effects.into_iter().for_each(|by| self.start(by));
    }

    /// What starts when these monsters are turned up. Whether it can is settled while they're still face down.
    fn flip_effects(&self, spots: &[Spot]) -> Vec<Use> {
        let face_down = spots.iter().filter(|&&spot| !self.is_face_up(spot));
        let effects = face_down.filter_map(|&spot| {
            let card = self.card_at(spot)?;
            Some(Use::new(card, spot.side, Some(spot), self.rules(card).flip.as_ref()?))
        });
        effects.filter(|by| self.can_use(by)).collect()
    }

    /// Its flip effect doesn't wait for its own chain.
    pub fn flip_at_once(&mut self, spot: Spot) {
        self.turn_up_as_it_lies(spot);
        if let Some((card, effect)) = self.card_at(spot).and_then(|card| Some((card, self.rules(card).flip.as_ref()?))) {
            (effect.run)(self, &Use::new(card, spot.side, Some(spot), effect));
        }
    }

    pub(crate) fn turn_up(&mut self, spot: Spot, position: Position) {
        if let Some(monster) = self.monster_mut(spot) {
            monster.position = position;
            let card = monster.card;
            self.events.push(Event::TurnedUp { spot, card, position });
        }
    }

    pub(crate) fn turn_up_as_it_lies(&mut self, spot: Spot) {
        if let Some(position) = self.monster(spot).map(|monster| monster.position.face_up()) {
            self.turn_up(spot, position);
        }
    }

    /// Everybody sees the cards that lie face down in these places. Nothing starts because of that.
    pub fn show(&mut self, which: impl Fn(Spot) -> bool) {
        let hidden = self.table().filter(|&spot| which(spot) && !self.is_face_up(spot));
        let shown: Vec<Event> = hidden.filter_map(|spot| Some(Event::Shown { spot, card: self.card_at(spot)? })).collect();
        self.events.extend(shown);
    }

    /// Turns a monster face down as it lies. It forgets most of what was done to it.
    pub fn turn_down(&mut self, spot: Spot) {
        let Some(monster) = self.monster(spot).filter(|monster| monster.position.is_face_up() && !self.is_out_of_reach(spot)) else {
            return;
        };
        let has_flip = self.rules(monster.card).flip.is_some();
        let Some(monster) = self.monster_mut(spot) else { return };
        monster.position = if monster.position.is_attack() { Position::SetInAttack } else { Position::Set };
        monster.ties.retain(|tie| match tie {
            Tie::Equip(_) | Tie::Hold(_) => true,
            Tie::Mark(mark) => matches!(mark.change, Change::Control(_)),
            Tie::Card(_) | Tie::Remembered(_) => false,
        });
        monster.state.turns = 0;
        monster.state.is_spent &= !has_flip;
        let card = monster.card;
        self.events.push(Event::TurnedDown { spot, card });
        self.happened(Moment::Set(spot));
    }

    /// Switches a monster between attack and defense position.
    pub fn change_position(&mut self, spot: Spot) {
        let Some(monster) = self.monster(spot) else { return };
        self.switch_to(
            spot,
            match monster.position {
                Position::Attack => Position::Defense,
                Position::Defense => Position::Attack,
                Position::Set => Position::SetInAttack,
                Position::SetInAttack => Position::Set,
            },
        );
    }

    /// Lays a monster the other way. This doesn't start a flip effect.
    pub fn switch_to(&mut self, spot: Spot, position: Position) {
        if self.is_out_of_reach(spot) {
            return;
        }
        let Some(monster) = self.monster_mut(spot) else { return };
        monster.position = position;
        let card = monster.card;
        self.events.push(Event::ChangedPosition { spot, position });
        if position.is_face_up() {
            self.trigger(if position.is_attack() { On::ToAttack } else { On::ToDefense }, card, spot.side, Some(spot));
        }
    }

    pub(crate) fn start_flip_effect(&mut self, card: Card, spot: Spot) {
        if let Some(effect) = &self.rules(card).flip {
            self.queue(Use::new(card, spot.side, Some(spot), effect));
        }
    }

    /// The monsters a player could give up.
    pub fn possible_tributes(&self, side: Side) -> Vec<Spot> {
        (0..ZONES).map(|zone| Spot::monster(side, zone)).filter(|&spot| self.can_tribute(spot)).collect()
    }

    /// Has a player give up a monster, if they can.
    pub fn ask_tribute(&mut self, side: Side, by: &Use) {
        let spots = self.possible_tributes(side);
        if !spots.is_empty() {
            self.ask_for(side, by, Ask::Tribute(spots), |duel, _, choice| {
                if let Choice::Spot(spot) = choice {
                    duel.tribute(spot);
                }
            });
        }
    }
}
