use super::destroying::is_face_up;
use super::names::is_named;
use super::{duty, was_flipped, Cards};
use crate::card::Race;
use crate::duel::Duel;
use crate::effect::{Effect, Use, EFFECT};
use crate::rules::{on_flip, Rules, Settling, NOTHING};
use crate::table::Spot;
use crate::worth::Change;

/// The castle and the king who lives there make others or themselves stronger for some turns.
pub const CARDS: Cards = &[
    (
        "Castle of Dark Illusions",
        Rules {
            tied_change: Some(|duel, _, spot| if duel.race(spot) == Race::Zombie { Change::Add(200, 200) } else { Change::Nothing }),
            standby: duty(200, |duel, by| {
                let Some(castle) = by.spot.filter(|&spot| by.user == duel.active() && was_flipped(duel, spot)) else { return };
                let Some(state) = duel.state_mut(castle).filter(|state| state.turns < 4) else { return };
                state.turns += 1;
                if duel.works(castle) {
                    strengthen(duel, by, |duel, zombie| duel.is_tied(castle, zombie));
                }
            }),
            ..on_flip(Effect {
                run: |duel, by| {
                    if let Some(castle) = by.spot.filter(|&spot| duel.is_there(by) && duel.is_face_up(spot)) {
                        duel.count(castle, by.user);
                        strengthen(duel, by, |_, _| true);
                    }
                },
                ..EFFECT
            })
        },
    ),
    (
        "Pumpking the King of Ghosts",
        Rules {
            own_change: Some(|duel, own| {
                let more = duel.state(own).map_or(0, |state| state.turns as i32 * 100);
                Change::Add(more, more)
            }),
            settles: Some(Settling { order: 0, run: |duel, by| has_castle(duel) && by.spot.is_some_and(|king| grow(duel, king, 1)) }),
            standby: duty(200, |duel, by| {
                if let Some(king) = by.spot.filter(|_| by.user == duel.active() && has_castle(duel)) {
                    grow(duel, king, 5);
                }
            }),
            ..NOTHING
        },
    ),
];

fn strengthen(duel: &mut Duel, by: &Use, which: impl Fn(&Duel, Spot) -> bool) {
    let zombies: Vec<Spot> = duel.monsters().filter(|&spot| is_face_up(duel, spot, Race::Zombie) && which(duel, spot)).collect();
    zombies.into_iter().for_each(|zombie| duel.tie(by, zombie));
}

/// Whether or not it works.
fn has_castle(duel: &Duel) -> bool {
    duel.monsters().any(|spot| duel.is_face_up(spot) && is_named(duel, spot, "Castle of Dark Illusions"))
}

/// Once as soon as the castle is out, then every turn as long as there are fewer than `most`.
fn grow(duel: &mut Duel, king: Spot, most: u8) -> bool {
    let grows = duel.state_mut(king).filter(|state| state.turns < most);
    grows.map(|state| state.turns += 1).is_some()
}
