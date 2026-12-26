//! Cards that clear the table of monsters and let everybody get new ones.
use super::Cards;
use crate::card::{Card, Frame};
use crate::duel::{Duel, Position, Side};
use crate::effect::{Effect, Moment, Use, EFFECT};
use crate::rules::{on_flip, used, Rules};
use crate::table::{Spot, Zone};

pub const CARDS: Cards = &[
    (
        "Cyber Jar",
        on_flip(Effect {
            run: |duel, by| {
                duel.destroy_where(|duel, spot| duel.monster(spot).is_some());
                duel.destroy_beaten_already();
                duel.all_at_once();
                turn_up_five(duel, by, duel.active(), 5, Vec::new());
            },
            ..EFFECT
        }),
    ),
    (
        "Morphing Jar #2",
        on_flip(Effect {
            run: |duel, _| {
                let monsters: Vec<Spot> = duel.monsters().collect();
                let counts = [Side::A, Side::B].map(|side| owned(duel, &monsters, side));
                duel.return_to_deck(&monsters);
                let sides = [duel.active(), duel.active().other()];
                sides.into_iter().filter(|&side| counts[side as usize] > 0).for_each(|side| duel.shuffle_deck(side));
                duel.all_at_once();
                let came = sides.into_iter().flat_map(|side| turn_up_monsters(duel, side, counts[side as usize])).collect();
                mix_up(duel, came);
            },
            ..EFFECT
        }),
    ),
    (
        "Major Riot",
        Rules {
            fits: |moment| matches!(moment, Moment::LeftTable { .. }),
            ..used(Effect {
                can_use: |duel, by| match by.moment {
                    Some(Moment::LeftTable { card, from, by: other, .. }) => {
                        let was_own = from.side == by.user && other != by.user && from.monster_zone().is_some();
                        was_own && duel[card.owner].hand.contains(&card)
                    }
                    _ => false,
                },
                run: |duel, by| {
                    let monsters: Vec<Spot> = duel.monsters().collect();
                    let counts = [Side::A, Side::B].map(|side| owned(duel, &monsters, side));
                    duel.return_to_hand(&monsters);
                    duel.all_at_once();
                    set_from_hand(duel, by, duel.active(), counts, Vec::new());
                },
                ..EFFECT
            })
        },
    ),
];

/// How many of these monsters go back to this player.
fn owned(duel: &Duel, monsters: &[Spot], side: Side) -> usize {
    let is_theirs = |&card: &Card| card.owner == side && duel.printed(card).frame != Frame::Fusion;
    monsters.iter().filter_map(|&spot| duel.card_at(spot)).filter(is_theirs).count()
}

/// Weak monsters among the top cards of both decks are summoned, the others go to the hand.
fn turn_up_five(duel: &mut Duel, by: &Use, side: Side, left: usize, came: Vec<Card>) {
    if left == 0 {
        if side == duel.active() {
            return turn_up_five(duel, by, side.other(), 5, came);
        }
        duel.shuffle_hands();
        return mix_up(duel, came);
    }
    let next = move |duel: &mut Duel, by: &Use, new: Option<Card>| {
        turn_up_five(duel, by, side, left - 1, came.iter().copied().chain(new).collect());
    };
    let Some(&card) = duel[side].deck.front() else { return next(duel, by, None) };
    if !is_weak(duel, card) || duel.special_only(card).is_some() {
        duel.deck_to_hand(side, card);
        next(duel, by, None);
    } else if duel.can_special_summon(card.owner) {
        duel.ask_position(card.owner, by, card, Position::Set, move |duel, by, position| {
            duel.special_summon(card.owner, card, position);
            next(duel, by, Some(card));
        });
    } else {
        duel.discard_from_deck(side, 1);
        next(duel, by, None);
    }
}

/// Turns up cards until there were so many monsters. The weak ones are summoned, everything else is discarded.
fn turn_up_monsters(duel: &mut Duel, side: Side, count: usize) -> Vec<Card> {
    let (mut left, mut came) = (count, Vec::new());
    while let Some(&card) = duel[side].deck.front().filter(|_| left > 0) {
        left -= duel.kind(card).is_monster() as usize;
        if is_weak(duel, card) && duel.is_summonable(side, card) && duel.can_special_summon(card.owner) {
            let is_shown = duel.special_only(card).is_some();
            duel.special_summon(card.owner, card, if is_shown { Position::Defense } else { Position::Set });
            came.push(card);
        } else {
            duel.discard_from_deck(side, 1);
        }
    }
    came
}

/// Each player sets as many weak monsters as they got back.
fn set_from_hand(duel: &mut Duel, by: &Use, side: Side, left: [usize; 2], came: Vec<Card>) {
    let can_set = |&card: &Card| is_weak(duel, card) && duel.special_only(card).is_none();
    let hand = duel[side].hand.iter().enumerate().filter(|(_, card)| can_set(card));
    let choices: Vec<Spot> = hand.map(|(place, _)| Spot { side, zone: Zone::Hand(place) }).collect();
    if left[side as usize] == 0 || choices.is_empty() || !duel.can_special_summon(side) {
        if side == duel.active() {
            return set_from_hand(duel, by, side.other(), left, came);
        }
        return mix_up(duel, came);
    }
    duel.ask_spot(side, by, choices, move |duel, by, spot| {
        let Some(card) = duel.card_at(spot) else { return };
        duel.special_summon(side, card, Position::Set);
        let mut left = left;
        left[side as usize] -= 1;
        set_from_hand(duel, by, side, left, came.iter().copied().chain([card]).collect());
    });
}

fn is_weak(duel: &Duel, card: Card) -> bool {
    duel.kind(card).is_monster() && duel.printed(card).level <= 4
}

/// Nobody knows any more which of the new face-down monsters is which.
fn mix_up(duel: &mut Duel, came: Vec<Card>) {
    for side in [duel.active(), duel.active().other()] {
        duel.shuffle_set_monsters(side, &came);
    }
}
