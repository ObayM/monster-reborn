use super::Cards;
use crate::card::Card;
use crate::duel::Duel;
use crate::effect::{on_flip, used, Act, Cost, Effect, Rules, Target, Targets, Use, EFFECT, NOTHING};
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
                if duel[target.card.owner].graveyard.contains(&target.card) {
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

fn pays_with_monsters(duel: &Duel, by: &Use) -> bool {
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
