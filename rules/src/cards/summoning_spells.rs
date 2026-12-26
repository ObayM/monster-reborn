//! Spells and traps that bring monsters out of the hand or the deck.
use super::names::{counts_as, is_named};
use super::Cards;
use crate::card::{Card, Race};
use crate::duel::{Duel, Phase, Position};
use crate::effect::{used, Act, Cost, Effect, Moment, Rules, Use, EFFECT};
use crate::table::{Spot, Zone};
use crate::ties::PlayerMark;

pub const CARDS: Cards = &[
    (
        "Insect Imitation",
        used(Effect {
            can_use: |duel, by| duel.allows(Act::SpecialSummon(by.user)),
            cost: Cost::Tribute(1, |duel, by, spot| duel.card_at(spot).is_some_and(|card| !next_insects(duel, by, card).is_empty())),
            run: |duel, by| {
                let Some(&(tribute, _)) = by.tributes.first() else { return };
                if duel.can_special_summon(by.user) {
                    let insects = next_insects(duel, by, tribute);
                    duel.ask_card(by.user, by, insects, |duel, by, card| duel.ask_to_summon_from_deck(by, card));
                }
            },
            ..EFFECT
        }),
    ),
    (
        "Dark Magic Curtain",
        used(Effect {
            can_use: |duel, by| duel.can_special_summon(by.user) && !duel[by.user].got_monster && dark_magician(duel, by).is_some(),
            cost: Cost::Other(|duel, by| {
                let half = duel[by.user].life / 2;
                duel.lose_life(by.user, half);
            }),
            always_runs: true,
            run: |duel, by| {
                let can_summon = duel.can_special_summon(by.user) && !duel[by.user].has_summoned && !duel.is_stopped_now();
                let Some(card) = dark_magician(duel, by).filter(|_| can_summon) else {
                    return duel.mark_player(by.user, PlayerMark::NoSummons, 0);
                };
                duel.ask_position(by.user, by, card, Position::Defense, move |duel, by, position| {
                    duel.special_summon(by.user, card, position);
                    duel.shuffle_deck(by.user);
                    duel.mark_player(by.user, PlayerMark::NoSummons, 0);
                });
            },
            ..EFFECT
        }),
    ),
    (
        "Elegant Egotist",
        used(Effect {
            can_use: finds_harpie,
            run: |duel, by| {
                if !finds_harpie(duel, by) {
                    return;
                }
                let is_harpie = |card: &&Card| ["Harpie Lady", "Cyber Harpie Lady", "Harpie Lady Sisters"].contains(&duel.name(**card));
                let own = &duel[by.user];
                let harpies = own.hand.iter().chain(&own.deck).filter(is_harpie).copied().collect();
                duel.ask_card(by.user, by, harpies, |duel, by, card| {
                    if duel[by.user].hand.contains(&card) {
                        duel.ask_to_summon(by.user, by, card, Position::Defense);
                    } else {
                        duel.ask_to_summon_from_deck(by, card);
                    }
                });
            },
            ..EFFECT
        }),
    ),
    (
        "The Flute of Summoning Dragon",
        used(Effect {
            can_use: |duel, by| can_play_flute(duel, by),
            run: |duel, by| {
                duel.all_at_once();
                call_dragon(duel, by);
            },
            ..EFFECT
        }),
    ),
    (
        "Ultimate Offering",
        Rules {
            power: Some(Effect {
                can_use: |duel, by| {
                    let is_time = if by.user == duel.active() {
                        matches!(duel.phase(), Phase::Main1 | Phase::Main2)
                    } else {
                        duel.phase() == Phase::Battle
                    };
                    is_time && !duel.normal_summons(by.user).is_empty()
                },
                cost: Cost::Life(500),
                run: summon_one_more,
                ..EFFECT
            }),
            fits: |moment| *moment == Moment::BattleEnds,
            ..used(Effect { can_use: |duel, by| duel[by.user].life > 500, cost: Cost::PowerNow, run: summon_one_more, ..EFFECT })
        },
    ),
    ("Last Will", used(Effect { run: |duel, by| duel.allow_today(by, &CALL_WEAK), ..EFFECT })),
    (
        "Chosen One",
        used(Effect {
            can_use: |duel, by| {
                let others = duel.fitting_in_hand(by, |duel, card| !duel.kind(card).is_monster()).len();
                duel.can_special_summon(by.user) && others >= 2 && !summonable_in_hand(duel, by).is_empty()
            },
            run: |duel, by| {
                let others = duel.fitting_in_hand(by, |duel, card| !duel.kind(card).is_monster()).len();
                if duel.can_special_summon(by.user) && others >= 2 {
                    pick_monster(duel, by);
                }
            },
            ..EFFECT
        }),
    ),
];

const CALL_WEAK: Effect = Effect {
    can_use: |duel, by| duel[by.user].lost_monster && duel.can_special_summon(by.user) && !weak_in_deck(duel, by).is_empty(),
    run: |duel, by| {
        if duel.can_special_summon(by.user) {
            let weak = weak_in_deck(duel, by);
            // the original doesn't shuffle here
            duel.ask_card(by.user, by, weak, |duel, by, card| duel.ask_to_summon(by.user, by, card, Position::Defense));
        }
    },
    ..EFFECT
};

fn summon_one_more(duel: &mut Duel, by: &Use) {
    if duel.is_there(by) && !duel.is_in_fight() {
        duel.ask_to_summon_one(by.user);
    }
}

fn weak_in_deck(duel: &Duel, by: &Use) -> Vec<Card> {
    let is_weak = |card: &Card| duel.is_summonable(by.user, *card) && duel.printed(*card).attack <= 1500;
    duel[by.user].deck.iter().copied().filter(is_weak).collect()
}

/// Insects in the deck one level above this tribute.
fn next_insects(duel: &Duel, by: &Use, tribute: Card) -> Vec<Card> {
    let level = duel.printed(tribute).level + 1;
    let fits = |&card: &Card| {
        let stats = duel.printed(card);
        duel.is_summonable(by.user, card) && stats.race == Race::Insect && stats.level == level
    };
    duel[by.user].deck.iter().copied().filter(fits).collect()
}

fn dark_magician(duel: &Duel, by: &Use) -> Option<Card> {
    const FIT: [&str; 3] = ["Dark Magician", "Skilled Dark Magician", "Dark Eradicator Warlock"];
    duel[by.user].deck.iter().copied().find(|&card| FIT.contains(&duel.name(card)))
}

fn finds_harpie(duel: &Duel, by: &Use) -> bool {
    duel.can_special_summon(by.user) && duel.monsters().any(|spot| duel.is_face_up(spot) && counts_as(duel, spot, "Harpie Lady"))
}

fn dragons_in_hand(duel: &Duel, by: &Use) -> Vec<Spot> {
    duel.fitting_in_hand(by, |duel, card| {
        let is_dragon = duel.kind(card).is_monster() && duel.printed(card).race == Race::Dragon;
        is_dragon && duel.rules(card).special_only.is_none()
    })
}

fn can_play_flute(duel: &Duel, by: &Use) -> bool {
    let has_lord = duel.working().any(|spot| is_named(duel, spot, "Lord of D."));
    duel.can_special_summon(by.user) && has_lord && !dragons_in_hand(duel, by).is_empty()
}

fn call_dragon(duel: &mut Duel, by: &Use) {
    if !can_play_flute(duel, by) {
        return;
    }
    let dragons = dragons_in_hand(duel, by);
    duel.ask_spot(by.user, by, dragons, |duel, by, spot| {
        let Some(card) = duel.card_at(spot) else { return };
        duel.ask_position(by.user, by, card, Position::Defense, move |duel, by, position| {
            duel.special_summon(by.user, card, position);
            if can_play_flute(duel, by) {
                duel.ask_yes_or_no(by.user, by, |duel, by, yes| {
                    if yes {
                        let dragons = dragons_in_hand(duel, by);
                        duel.ask_spot(by.user, by, dragons, |duel, by, spot| {
                            if let Some(card) = duel.card_at(spot) {
                                duel.ask_to_summon(by.user, by, card, Position::Defense);
                            }
                        });
                    }
                });
            }
        });
    });
}

fn summonable_in_hand(duel: &Duel, by: &Use) -> Vec<Spot> {
    let hand = duel[by.user].hand.iter().enumerate().filter(|(_, &card)| duel.is_summonable(by.user, card));
    hand.map(|(place, _)| Spot { side: by.user, zone: Zone::Hand(place) }).collect()
}

/// A monster and two other cards are mixed, the other player picks one and the rest goes to the graveyard.
fn pick_monster(duel: &mut Duel, by: &Use) {
    let monsters = summonable_in_hand(duel, by);
    duel.ask_spot(by.user, by, monsters, |duel, by, monster| pick_others(duel, by, vec![monster]));
}

fn pick_others(duel: &mut Duel, by: &Use, picked: Vec<Spot>) {
    let Some(cards) = picked.iter().map(|&spot| duel.card_at(spot)).collect::<Option<Vec<Card>>>().filter(|cards| cards.len() == 3) else {
        let mut others = duel.fitting_in_hand(by, |duel, card| !duel.kind(card).is_monster());
        others.retain(|spot| !picked.contains(spot));
        return duel.ask_spot(by.user, by, others, move |duel, by, other| pick_others(duel, by, [&picked[..], &[other]].concat()));
    };
    let mut cards = cards;
    for last in [2, 1] {
        let place = duel.roll(last + 1);
        cards.swap(place, last);
    }
    duel.ask_card(by.user.other(), by, cards.clone(), move |duel, by, chosen| {
        cards.iter().filter(|&&card| card != chosen).for_each(|&card| duel.hand_to_graveyard(card));
        if duel.kind(chosen).is_monster() {
            duel.ask_to_summon(by.user, by, chosen, Position::Defense);
        } else {
            duel.hand_to_graveyard(chosen);
        }
    });
}
