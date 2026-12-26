use crate::duel::{Duel, Event, Monster, Phase, Position, Side, ZONES};
use std::fmt;

/// The zones of the monsters given up for a summon, in the order they were picked.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Tributes {
    None,
    One(usize),
    Two(usize, usize),
}

impl Tributes {
    pub fn zones(self) -> impl Iterator<Item = usize> {
        let (first, second) = match self {
            Tributes::None => (None, None),
            Tributes::One(zone) => (Some(zone), None),
            Tributes::Two(first, second) => (Some(first), Some(second)),
        };
        first.into_iter().chain(second)
    }
}

/// What the player whose turn it is can do. `hand` is a place in the hand, `zone` one on the table.
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Move {
    Summon { hand: usize, tributes: Tributes },
    Set { hand: usize, tributes: Tributes },
    FlipSummon { zone: usize },
    ChangePosition { zone: usize },
    BeginBattle,
    Attack { zone: usize, target: Option<usize> },
    EndBattle,
    EndTurn,
    Discard { hand: usize },
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct IllegalMove(pub Move);

impl fmt::Display for IllegalMove {
    fn fmt(&self, f: &mut fmt::Formatter) -> fmt::Result {
        write!(f, "{:?} is not allowed now", self.0)
    }
}

impl std::error::Error for IllegalMove {}

impl Duel {
    /// Everything the player whose turn it is can do now, nothing when the duel is over.
    pub fn legal_moves(&self) -> Vec<Move> {
        let mut moves = Vec::new();
        if self.outcome.is_some() {
            return moves;
        }
        let side = self.active;
        match self.phase {
            Phase::Main1 | Phase::Main2 => {
                self.add_summons(side, &mut moves);
                for (zone, monster) in self[side].occupied() {
                    if !monster.position_locked {
                        moves.push(if monster.position == Position::Set {
                            Move::FlipSummon { zone }
                        } else {
                            Move::ChangePosition { zone }
                        });
                    }
                }
                if self.can_battle(side) {
                    moves.push(Move::BeginBattle);
                }
                moves.push(Move::EndTurn);
            }
            Phase::Battle => {
                for zone in (0..ZONES).filter(|&zone| self.can_attack(side, zone)) {
                    if self[side.other()].has_monsters() {
                        moves.extend(self[side.other()].occupied().map(|(target, _)| Move::Attack { zone, target: Some(target) }));
                    } else {
                        moves.push(Move::Attack { zone, target: None });
                    }
                }
                moves.push(Move::EndBattle);
            }
            Phase::End => moves.extend((0..self[side].hand.len()).map(|hand| Move::Discard { hand })),
        }
        moves
    }

    fn add_summons(&self, side: Side, moves: &mut Vec<Move>) {
        let player = &self[side];
        if player.has_summoned {
            return;
        }
        for (hand, card) in player.hand.iter().enumerate() {
            let mut add = |tributes| moves.extend([Move::Summon { hand, tributes }, Move::Set { hand, tributes }]);
            match self.stats(card.id).tributes_needed() {
                0 if player.free_zone().is_some() => add(Tributes::None),
                0 => {}
                1 => player.occupied().for_each(|(zone, _)| add(Tributes::One(zone))),
                _ => {
                    for (first, _) in player.occupied() {
                        for (second, _) in player.occupied().filter(|&(zone, _)| zone != first) {
                            add(Tributes::Two(first, second));
                        }
                    }
                }
            }
        }
    }

    pub fn play(&mut self, chosen: Move) -> Result<(), IllegalMove> {
        if !self.legal_moves().contains(&chosen) {
            return Err(IllegalMove(chosen));
        }
        match chosen {
            Move::Summon { hand, tributes } => self.summon(hand, tributes, Position::Attack),
            Move::Set { hand, tributes } => self.summon(hand, tributes, Position::Set),
            Move::FlipSummon { zone } => self.turn_monster(zone, Position::Attack),
            Move::ChangePosition { zone } => {
                let in_attack = self[self.active].monsters[zone].is_some_and(|m| m.position == Position::Attack);
                self.turn_monster(zone, if in_attack { Position::Defense } else { Position::Attack });
            }
            Move::BeginBattle => self.begin_phase(Phase::Battle),
            Move::Attack { zone, target } => self.attack(zone, target),
            Move::EndBattle => self.begin_phase(Phase::Main2),
            Move::EndTurn => self.begin_end_phase(),
            Move::Discard { hand } => self.discard(hand),
        }
        Ok(())
    }

    /// The monster goes where the first tribute was, or into the first free zone.
    fn summon(&mut self, hand: usize, tributes: Tributes, position: Position) {
        let side = self.active;
        let Some(zone) = tributes.zones().next().or(self[side].free_zone()) else { return };
        let card = self[side].hand.remove(hand);
        for zone in tributes.zones() {
            if let Some(card) = self.send_to_graveyard(side, zone) {
                self.events.push(Event::Tributed { side, zone, card });
            }
        }
        self[side].monsters[zone] = Some(Monster { card, position, position_locked: true, has_attacked: false });
        self[side].has_summoned = true;
        self.events.push(if position == Position::Set { Event::Set { side, zone, card } } else { Event::Summoned { side, zone, card } });
    }

    fn turn_monster(&mut self, zone: usize, position: Position) {
        let side = self.active;
        let Some(monster) = &mut self[side].monsters[zone] else { return };
        let was_set = monster.position == Position::Set;
        monster.position = position;
        monster.position_locked = true;
        let card = monster.card;
        self.events.push(if was_set {
            Event::TurnedUp { side, zone, card, position }
        } else {
            Event::ChangedPosition { side, zone, position }
        });
    }
}
