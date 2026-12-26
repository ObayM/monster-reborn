use super::{weaken_winner, Cards};
use crate::card::Kind;
use crate::duel::{Duel, Event, Side};
use crate::effect::{Cost, Effect, Moment, Targets, Use, EFFECT};
use crate::fighting::{Fighting, PLAIN};
use crate::rules::{on_flip, used, On, Rules, Settling, NOTHING};
use crate::table::{Spot, Zone};

pub const CARDS: Cards = &[
    (
        "Delinquent Duo",
        used(Effect {
            can_use: opponent_has_hand,
            cost: Cost::Life(1000),
            target: Targets::Opponent,
            run: |duel, by| {
                duel.discard_at_random(by.player);
                duel.ask_discard(by.player, by, 1, |_, _| {});
            },
            ..EFFECT
        }),
    ),
    (
        "Confiscation",
        used(Effect {
            can_use: opponent_has_hand,
            cost: Cost::Life(1000),
            target: Targets::Opponent,
            run: |duel, by| {
                if by.player == by.user {
                    return duel.ask_discard(by.user, by, 1, |_, _| {});
                }
                duel.ask_hand(by.user, by, by.player, |duel, by, hand| duel.discard(by.player, hand));
            },
            ..EFFECT
        }),
    ),
    (
        "Card Destruction",
        used(Effect {
            can_use: |duel, by| duel[by.user].deck.len() >= duel.hand_besides(by),
            run: |duel, _| {
                let sides = [duel.active(), duel.active().other()];
                let counts = sides.map(|side| duel[side].hand.len());
                for (side, count) in sides.into_iter().zip(counts) {
                    (0..count).rev().for_each(|hand| duel.discard(side, hand));
                }
                draw_together(duel, sides, counts);
            },
            ..EFFECT
        }),
    ),
    (
        "Morphing Jar",
        on_flip(Effect {
            run: |duel, by| {
                let sides = [by.user, by.user.other()];
                for side in sides {
                    duel.discard_all(side);
                }
                draw_together(duel, sides, [5, 5]);
            },
            ..EFFECT
        }),
    ),
    (
        "The Cheerful Coffin",
        used(Effect { can_use: has_monster, target: Targets::User, run: |duel, by| discard_monsters(duel, by, 3), ..EFFECT }),
    ),
    (
        "Rigras Leever",
        Rules {
            fighting: Fighting { at_the_end: weaken_winner, ..PLAIN },
            ..on_flip(Effect {
                run: |duel, by| duel.ask_discard(by.user, by, 1, |duel, by| duel.ask_discard(by.user.other(), by, 1, |_, _| {})),
                ..EFFECT
            })
        },
    ),
    (
        "Hiro's Shadow Scout",
        on_flip(Effect {
            run: |duel, by| {
                let side = by.user.other();
                duel[side].shuffle_hand = true;
                let mut has_spells = false;
                for _ in 0..3 {
                    let drawn = duel.draw(side);
                    if drawn.is_some_and(|card| matches!(duel.kind(card), Kind::Spell(_))) {
                        duel.discard(side, duel[side].hand.len() - 1);
                        has_spells = true;
                    }
                }
                duel.trigger_all(On::OpponentDrew, side.other(), Some(Moment::Drew(side)));
                duel.together(|duel| {
                    if !has_spells {
                        duel.happened(Moment::Drew(side));
                    }
                });
            },
            ..EFFECT
        }),
    ),
    ("Minar", Rules { on: &[(On::Discarded, Effect { run: |duel, by| duel.damage(by.user.other(), 1000), ..EFFECT })], ..NOTHING }),
    (
        "Broww, Huntsman of Dark World",
        Rules { on: &[(On::Discarded, Effect { run: |duel, by| duel.draw_cards(by.user, 2), ..EFFECT })], ..NOTHING },
    ),
    (
        "Forced Requisition",
        Rules {
            fits: |moment| matches!(moment, Moment::Discarded(_)),
            watches: Some(|duel, from, event| {
                if matches!(event, Event::Discarded { side, .. } if side == from.side) {
                    let is_first = duel.state(from).is_some_and(|state| state.counted == [0, 0]);
                    duel.count(from, from.side);
                    if let Some(card) = duel.card_at(from).filter(|_| is_first) {
                        duel.queue(Use { is_power: true, ..Use::new(card, from.side, Some(from), &DISCARD_AS_MANY) });
                    }
                }
            }),
            ..used(Effect { can_use: |_, by| by.moment == Some(Moment::Discarded(by.user)), ..EFFECT })
        },
    ),
    (
        "Magic Thorn",
        Rules {
            watches: Some(|duel, from, event| {
                if matches!(event, Event::Discarded { side, card } if side != from.side && card.owner == side) {
                    duel.count(from, from.side.other());
                }
            }),
            settles: Some(Settling {
                order: 2,
                run: |duel, by| {
                    let Some([a, b]) = duel.take_count(by) else { return false };
                    duel.damage(by.user.other(), (a + b) as u16 * 500);
                    true
                },
            }),
            ..used(EFFECT)
        },
    ),
];

const DISCARD_AS_MANY: Effect = Effect {
    run: |duel, by| {
        if let Some([a, b]) = duel.take_count(by) {
            duel.ask_discard(by.user.other(), by, (a + b) as usize, |_, _| {});
        }
    },
    ..EFFECT
};

pub(super) fn opponent_has_hand(duel: &Duel, by: &Use) -> bool {
    !duel[by.user.other()].hand.is_empty()
}

fn draw_together(duel: &mut Duel, sides: [Side; 2], counts: [usize; 2]) {
    duel.together(|duel| {
        for (side, count) in sides.into_iter().zip(counts) {
            duel.draw_cards(side, count);
        }
    });
}

fn has_monster(duel: &Duel, by: &Use) -> bool {
    duel[by.user].hand.iter().any(|&card| duel.kind(card).is_monster())
}

/// One, and then as many more as the player wants.
fn discard_monsters(duel: &mut Duel, by: &Use, most: usize) {
    let hand = duel[by.player].hand.iter().enumerate().filter(|(_, &card)| duel.kind(card).is_monster());
    let monsters: Vec<Spot> = hand.map(|(hand, _)| Spot { side: by.player, zone: Zone::Hand(hand) }).collect();
    if monsters.is_empty() {
        return offer_discard(duel, by, most - 1);
    }
    duel.ask_spot(by.player, by, monsters, move |duel, by, spot| {
        if let Zone::Hand(hand) = spot.zone {
            duel.discard(by.player, hand);
        }
        offer_discard(duel, by, most - 1);
    });
}

/// Even when the discarding was turned around the original looks for monsters in the user's own hand.
fn offer_discard(duel: &mut Duel, by: &Use, most: usize) {
    if most > 0 && has_monster(duel, by) {
        duel.ask_yes_or_no(by.player, by, move |duel, by, yes| {
            if yes {
                discard_monsters(duel, by, most);
            }
        });
    }
}
