use super::Cards;
use crate::card::Card;
use crate::duel::Duel;
use crate::effect::{on_flip, used, Act, Cost, Effect, On, Rules, Target, Targets, Use, EFFECT, NOTHING};
use crate::table::Spot;
use crate::ties::PlayerMark;
use crate::worth::Change;

pub const CARDS: Cards = &[
    ("Dark Magician of Chaos", Rules { empties_graveyards: true, ..NOTHING }),
    (
        "Lady Assailant of Flames",
        on_flip(Effect {
            can_use: |duel, by| duel[by.user].deck.len() >= 3,
            cost: Cost::Other(|duel, by| duel.remove_from_deck(by.user, 3)),
            run: |duel, by| duel.damage(by.user.other(), 800),
            ..EFFECT
        }),
    ),
    (
        "Fire Sorcerer",
        on_flip(Effect {
            can_use: |duel, by| duel[by.user].hand.len() >= 2,
            cost: Cost::Other(|duel, by| {
                for _ in 0..2 {
                    if let Some(hand) = duel.random_in_hand(by.user) {
                        duel.remove(duel[by.user].hand[hand]);
                    }
                }
            }),
            run: |duel, by| duel.damage(by.user.other(), 800),
            ..EFFECT
        }),
    ),
    (
        "Gravedigger Ghoul",
        used(remove_buried(Targets::Ask(|duel, by| pick_to_remove(duel, by, opponents_buried_monsters(duel, by), 2)), |duel, by| {
            can_remove(duel, by, opponents_buried_monsters(duel, by))
        })),
    ),
    (
        "Soul Release",
        used(remove_buried(Targets::Ask(|duel, by| pick_to_remove(duel, by, all_buried(duel, by), 5)), |duel, by| {
            can_remove(duel, by, all_buried(duel, by))
        })),
    ),
    (
        "Kycoo the Ghost Destroyer",
        Rules {
            forbids: Some(|_, from, act| matches!(act, Act::RemoveBuried(side) if side != from.side)),
            on: &[(
                On::DealtDamage,
                remove_buried(
                    Targets::Ask(|duel, by| {
                        if can_remove(duel, by, opponents_buried_monsters(duel, by)) {
                            duel.ask_yes_or_no(by.user, by, |duel, by, yes| {
                                if yes {
                                    pick_to_remove(duel, by, opponents_buried_monsters(duel, by), 2);
                                }
                            });
                        }
                    }),
                    |duel, by| can_remove(duel, by, opponents_buried_monsters(duel, by)),
                ),
            )],
            ..NOTHING
        },
    ),
    ("Spirit Elimination", used(Effect { run: |duel, by| duel.mark_player(by.user, PlayerMark::PaysWithMonsters, 0), ..EFFECT })),
    (
        "Bazoo the Soul-Eater",
        Rules {
            power: Some(Effect {
                once_a_turn: true,
                can_use: |duel, by| {
                    let can_pay = match pays_with_monsters(duel, by) {
                        true => own_monsters(duel, by).len() > 1,
                        false => !own_buried_monsters(duel, by).is_empty(),
                    };
                    can_pay && duel.allows(Act::RemoveBuried(by.user))
                },
                cost: Cost::Other(|duel, by| {
                    if pays_with_monsters(duel, by) {
                        return remove_own_monsters(duel, by, 0, 3);
                    }
                    duel.ask_cards(by.user, by, own_buried_monsters(duel, by), 3, true, |duel, _, picked| {
                        duel.using().option = picked.len();
                        picked.into_iter().for_each(|card| duel.remove(card));
                    });
                }),
                run: |duel, by| {
                    if let Some(spot) = by.spot.filter(|_| duel.is_there(by)) {
                        duel.mark_for_turns(by, spot, Change::Add(by.option as i32 * 300, 0), 1);
                    }
                },
                ..EFFECT
            }),
            ..NOTHING
        },
    ),
    ("Skull Lair", Rules { power: Some(DESTROY_LEVEL), ..used(Effect { cost: Cost::PowerNow, run: DESTROY_LEVEL.run, ..EFFECT }) }),
    (
        "Burial from a Different Dimension",
        used(Effect {
            can_use: |duel, by| own_removed_monsters(duel, by).len() >= 5 && !removes_the_dead(duel),
            run: |duel, by| {
                let monsters = own_removed_monsters(duel, by);
                if monsters.len() >= 5 && !removes_the_dead(duel) {
                    duel.ask_cards(by.user, by, monsters, 3, false, |duel, _, picked| {
                        picked.into_iter().for_each(|card| duel.removed_to_graveyard(card));
                    });
                }
            },
            ..EFFECT
        }),
    ),
];

/// `Use::option` is the level.
const DESTROY_LEVEL: Effect = Effect {
    can_use: |duel, by| {
        let monsters = if pays_with_monsters(duel, by) { own_monsters(duel, by).len() } else { own_buried_monsters(duel, by).len() };
        duel.allows(Act::RemoveBuried(by.user)) && (1..=monsters).any(|level| !of_level(duel, level).is_empty())
    },
    cost: Cost::Other(|duel, by| if pays_with_monsters(duel, by) { remove_for_level(duel, by, 0) } else { pick_for_level(duel, by) }),
    run: |duel, by| {
        if duel.is_there(by) {
            duel.ask_spot(by.user, by, of_level(duel, by.option), |duel, _, spot| duel.destroy(&[spot]));
        }
    },
    ..EFFECT
};

/// The face-up monsters with this level.
fn of_level(duel: &Duel, level: usize) -> Vec<Spot> {
    let has_level = |&spot: &Spot| duel.is_face_up(spot) && level > 0 && level_at(duel, spot) == level;
    duel.monsters().filter(has_level).collect()
}

fn level_at(duel: &Duel, spot: Spot) -> usize {
    duel.card_at(spot).map_or(0, |card| duel.printed(card).level.into())
}

/// Cards of the own graveyard, as many as a monster has levels.
fn pick_for_level(duel: &mut Duel, by: &Use) {
    duel.ask_cards(by.user, by, own_buried_monsters(duel, by), 12, true, |duel, by, picked| {
        if of_level(duel, picked.len()).is_empty() {
            return pick_for_level(duel, by);
        }
        duel.using().option = picked.len();
        picked.into_iter().for_each(|card| duel.remove(card));
    });
}

/// Own monsters one after another, for as long as that still leads to a level.
fn remove_for_level(duel: &mut Duel, by: &Use, removed: usize) {
    duel.using().option = removed;
    let own = own_monsters(duel, by);
    if duel.monsters().any(|spot| (removed + 1..=removed + own.len()).contains(&level_at(duel, spot))) {
        let can_stop = !of_level(duel, removed).is_empty();
        duel.ask_spot_or_stop(by.user, by, own, can_stop, move |duel, by, spot| {
            duel.remove_at(spot);
            remove_for_level(duel, by, removed + 1);
        });
    }
}

fn removes_the_dead(duel: &Duel) -> bool {
    duel.working().any(|spot| duel.rules_at(spot).is_some_and(|rules| rules.empties_graveyards))
}

/// So many cards in graveyards go out of the duel, the one picked last first.
const fn remove_buried(target: Targets, can_use: fn(&Duel, &Use) -> bool) -> Effect {
    Effect {
        can_use,
        target,
        run: |duel, by| {
            if !duel.allows(Act::RemoveBuried(by.user)) {
                return;
            }
            if pays_with_monsters(duel, by) {
                return duel.all_targets(by).into_iter().for_each(|spot| duel.remove_at(spot));
            }
            for target in by.targets.iter().rev() {
                if duel.is_in_graveyard(target.card) {
                    duel.remove(target.card);
                }
            }
        },
        ..EFFECT
    }
}

fn can_remove(duel: &Duel, by: &Use, buried: Vec<Card>) -> bool {
    let has_some = if pays_with_monsters(duel, by) { !own_monsters(duel, by).is_empty() } else { !buried.is_empty() };
    has_some && duel.allows(Act::RemoveBuried(by.user))
}

fn pick_to_remove(duel: &mut Duel, by: &Use, buried: Vec<Card>, most: usize) {
    if !can_remove(duel, by, buried.clone()) {
    } else if pays_with_monsters(duel, by) {
        pick_own_monsters(duel, by, Vec::new(), most);
    } else {
        duel.ask_cards(by.user, by, buried, most, true, |duel, _, picked| {
            duel.using().targets = picked.into_iter().map(Target::from).collect();
        });
    }
}

fn pick_own_monsters(duel: &mut Duel, by: &Use, picked: Vec<Spot>, most: usize) {
    let left = own_monsters(duel, by).into_iter().filter(|spot| !picked.contains(spot)).collect();
    if picked.len() < most {
        duel.ask_spot_or_stop(by.user, by, left, !picked.is_empty(), move |duel, by, spot| {
            let picked = [&picked[..], &[spot]].concat();
            let target = duel.card_at(spot).map(|card| Target { card, spot: Some(spot) });
            duel.using().targets.extend(target);
            pick_own_monsters(duel, by, picked, most);
        });
    }
}

/// One after another, and `Use::option` says how many.
fn remove_own_monsters(duel: &mut Duel, by: &Use, removed: usize, most: usize) {
    duel.using().option = removed;
    if removed < most {
        duel.ask_spot_or_stop(by.user, by, own_monsters(duel, by), removed > 0, move |duel, by, spot| {
            duel.remove_at(spot);
            remove_own_monsters(duel, by, removed + 1, most);
        });
    }
}

pub fn pays_with_monsters(duel: &Duel, by: &Use) -> bool {
    duel.has_mark(by.user, PlayerMark::PaysWithMonsters)
}

fn own_monsters(duel: &Duel, by: &Use) -> Vec<Spot> {
    duel.monsters().filter(|spot| spot.side == by.user).collect()
}

fn monsters_in(duel: &Duel, pile: &[Card]) -> Vec<Card> {
    pile.iter().copied().filter(|&card| duel.kind(card).is_monster()).collect()
}

fn own_buried_monsters(duel: &Duel, by: &Use) -> Vec<Card> {
    monsters_in(duel, &duel[by.user].graveyard)
}

fn opponents_buried_monsters(duel: &Duel, by: &Use) -> Vec<Card> {
    monsters_in(duel, &duel[by.user.other()].graveyard)
}

fn own_removed_monsters(duel: &Duel, by: &Use) -> Vec<Card> {
    monsters_in(duel, &duel[by.user].removed)
}

fn all_buried(duel: &Duel, by: &Use) -> Vec<Card> {
    [by.user.other(), by.user].into_iter().flat_map(|side| duel[side].graveyard.iter().copied()).collect()
}
