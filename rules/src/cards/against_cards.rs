use super::destroying::opponents_monster;
use super::{Cards, HALF_THE_LIFE, ITSELF};
use crate::card::Kind;
use crate::duel::{Duel, Side};
use crate::effect::{Cost, Effect, Moment, Targets, Use, EFFECT};
use crate::rules::{used, Act, Rules, NOTHING};
use crate::table::Spot;

pub const CARDS: Cards = &[
    (
        "Seven Tools of the Bandit",
        used(Effect {
            can_use: |duel, by| answers(duel, by, |kind| matches!(kind, Kind::Trap(_))),
            cost: Cost::Life(1000),
            run: |duel, by| duel.negate_and_destroy(by),
            ..EFFECT
        }),
    ),
    (
        "Magic Jammer",
        used(Effect { can_use: answers_spell, cost: Cost::Discard(1), run: |duel, by| duel.negate_and_destroy(by), ..EFFECT }),
    ),
    (
        "Riryoku Field",
        used(Effect {
            can_use: |duel, by| {
                let is_for_monster = |answered: &Use| {
                    let target = answered.targets.first().and_then(|target| target.spot);
                    let is_one = matches!(answered.effect.target, Targets::OnTable(_));
                    is_one && target.is_some_and(|spot| spot.monster_zone().is_some()) || duel.name(answered.card) == "Sebek's Blessing"
                };
                answers_spell(duel, by) && duel.answered(by).is_some_and(|link| is_for_monster(&link.by))
            },
            run: |duel, by| duel.negate_and_destroy(by),
            ..EFFECT
        }),
    ),
    (
        "Magic Drain",
        used(Effect {
            can_use: |duel, by| answers_spell(duel, by) && answers_opponent(duel, by),
            run: |duel, by| {
                let other = Use { user: by.user.other(), ..by.clone() };
                if !duel.can_pay(&other, ONE_SPELL) {
                    return duel.negate_and_destroy(by);
                }
                duel.ask_yes_or_no(other.user, by, move |duel, by, yes| {
                    if yes {
                        duel.pay(&other, ONE_SPELL);
                    } else {
                        duel.negate_and_destroy(by);
                    }
                });
            },
            ..EFFECT
        }),
    ),
    (
        "Solemn Judgment",
        stops_summons(Effect {
            can_use: |duel, by| being_summoned(duel, by).is_some() || answers(duel, by, |kind| !kind.is_monster()),
            cost: HALF_THE_LIFE,
            run: |duel, by| {
                // a spell or trap first, even when it was used on the summon
                if duel.answered(by).is_some_and(|link| !duel.kind(link.by.card).is_monster()) {
                    duel.negate_and_destroy(by);
                } else if let Some(spot) = being_summoned(duel, by) {
                    duel.destroy_negated(spot);
                }
            },
            ..EFFECT
        }),
    ),
    (
        "Horn of Heaven",
        stops_summons(Effect {
            can_use: |duel, by| being_summoned(duel, by).is_some(),
            cost: Cost::Tribute(1, |duel, by, spot| being_summoned(duel, by) != Some(spot)),
            run: |duel, by| {
                if let Some(spot) = being_summoned(duel, by) {
                    duel.destroy_negated(spot);
                }
            },
            ..EFFECT
        }),
    ),
    (
        "Breaker the Magical Warrior",
        Rules {
            power: Some(Effect {
                can_use: |duel, by| {
                    let can_pay = by.spot.is_some_and(|spot| duel.can_tribute(spot));
                    by.user != duel.active() && can_pay && answers_spell(duel, by) && answers_opponent(duel, by)
                },
                cost: ITSELF,
                is_quick: true,
                run: |duel, by| duel.negate_and_destroy(by),
                ..EFFECT
            }),
            // also in the middle of a fight
            fits: |_| true,
            ..NOTHING
        },
    ),
    (
        "Call of the Grave",
        used(Effect { can_use: |duel, by| answers_their(duel, by, "Monster Reborn"), run: |duel, by| duel.negate(by), ..EFFECT }),
    ),
    (
        "White Hole",
        used(Effect {
            can_use: |duel, by| answers_their(duel, by, "Dark Hole"),
            run: |duel, by| {
                duel.negate(by);
                duel.destroy_where(|duel, spot| opponents_monster(duel, by, spot));
            },
            ..EFFECT
        }),
    ),
    (
        "Anti Raigeki",
        used(Effect {
            can_use: |duel, by| answers_their(duel, by, "Raigeki"),
            run: |duel, by| {
                duel.negate(by);
                duel.destroy_where(|duel, spot| by.spot == Some(spot) || opponents_monster(duel, by, spot));
            },
            ..EFFECT
        }),
    ),
    (
        "Gryphon Wing",
        used(Effect {
            can_use: |duel, by| answers_their(duel, by, "Harpie's Feather Duster"),
            run: |duel, by| {
                duel.negate(by);
                duel.destroy_where(|duel, spot| spot.side != by.user && duel.spell(spot).is_some());
            },
            ..EFFECT
        }),
    ),
    (
        "Fake Trap",
        used(Effect {
            can_use: |duel, by| answers_opponent(duel, by) && !endangered_traps(duel, by).is_empty(),
            run: |duel, by| {
                let traps = endangered_traps(duel, by);
                if traps.is_empty() || !duel.is_there(by) {
                    return;
                }
                duel.show(|spot| traps.contains(&spot));
                duel.be_decoy(by);
                if duel.answered(by).is_some_and(|link| HITS_ONE.contains(&duel.name(link.by.card))) {
                    duel.destroy_where(|_, spot| by.spot == Some(spot));
                }
            },
            ..EFFECT
        }),
    ),
    (
        "Fairy's Hand Mirror",
        used(Effect {
            can_use: |duel, by| answers_spell(duel, by) && !other_targets(duel, by).is_empty(),
            target: Targets::Ask(|duel, by| duel.ask_target_of(by, other_targets(duel, by))),
            run: |duel, by| {
                if let (Some(_), Some(&target)) = (duel.target(by), by.targets.first()) {
                    duel.redirect(by, target);
                }
            },
            ..EFFECT
        }),
    ),
    (
        "Mystical Refpanel",
        used(Effect {
            can_use: |duel, by| duel.answered(by).is_some_and(|link| can_turn_around(duel, by, &link.by)),
            run: |duel, by| duel.turn_around(by),
            ..EFFECT
        }),
    ),
];

/// The other monsters that the opponent's spell or trap could have been used on.
pub fn other_targets(duel: &Duel, by: &Use) -> Vec<Spot> {
    let is_monster = |spot: &Spot| duel.monster(*spot).is_some();
    let is_card = |other: &&Use| other.user != by.user && !other.is_power && !duel.kind(other.card).is_monster();
    let card = duel.answered(by).map(|link| &link.by).filter(is_card);
    let card = card.filter(|card| matches!(duel.all_targets(card)[..], [target] if is_monster(&target)));
    card.map_or(Vec::new(), |card| duel.fitting(card).into_iter().filter(is_monster).collect())
}

/// Only with cards in hand against the cards that look at a hand, no matter whose they look at.
fn can_turn_around(duel: &Duel, by: &Use, spell: &Use) -> bool {
    const FOR_HANDS: [&str; 4] = ["The Inexperienced Spy", "Confiscation", "Delinquent Duo", "The Forceful Sentry"];
    let has_hand = |side: Side| !duel[side].hand.is_empty();
    let is_for_player = matches!(spell.effect.target, Targets::User | Targets::Opponent | Targets::Player);
    let name = duel.name(spell.card);
    matches!(duel.kind(spell.card), Kind::Spell(_))
        && is_for_player
        && (!FOR_HANDS.contains(&name) || has_hand(by.user))
        && (name != "The Cheerful Coffin" || has_hand(by.user.other()))
}

const ONE_SPELL: Cost = Cost::DiscardOne(|duel, card| matches!(duel.kind(card), Kind::Spell(_)) && duel.allows(Act::DiscardAsCost(card)));

const HITS_ONE: [&str; 7] = ["Mystical Space Typhoon", "Remove Trap", "Gust", "Driving Snow", "Trap Master", "Toy Magician", "Bait Doll"];
const HITS_ALL: [&str; 4] = ["Heavy Storm", "Harpie's Feather Duster", "Gryphon Wing", "Final Destiny"];

/// The other traps that the answered card is about to destroy. Not every card that can is known.
fn endangered_traps(duel: &Duel, by: &Use) -> Vec<Spot> {
    let Some(card) = duel.answered(by).map(|link| &link.by) else { return Vec::new() };
    let name = duel.name(card.card);
    let mut spots: Vec<Spot> = if HITS_ALL.contains(&name) {
        duel.spells().filter(|spot| spot.side == by.user).collect()
    } else if HITS_ONE.contains(&name) || name == "Tiger Dragon" {
        card.targets.iter().filter_map(|target| target.spot).collect()
    } else {
        Vec::new()
    };
    spots.retain(|&spot| by.spot != Some(spot) && duel.card_at(spot).is_some_and(|card| matches!(duel.kind(card), Kind::Trap(_))));
    spots
}

const fn stops_summons(effect: Effect) -> Rules {
    Rules { stops_summons: true, ..used(effect) }
}

/// The monster this is used on, whoever summons it.
fn being_summoned(duel: &Duel, by: &Use) -> Option<Spot> {
    match by.moment {
        Some(Moment::Summoning(spot)) if duel.card_at(spot).is_some() => Some(spot),
        _ => None,
    }
}

/// Whether it answers such a card on the table. What a card does from the graveyard can't be stopped, and neither can one
/// that was out before.
fn answers(duel: &Duel, by: &Use, fits: fn(Kind) -> bool) -> bool {
    let can_stop = |answered: &Use| answered.spot.is_some() && !answered.is_power && !duel.rules(answered.card).cannot_be_negated;
    duel.answered(by).is_some_and(|link| can_stop(&link.by) && fits(duel.kind(link.by.card)))
}

fn answers_spell(duel: &Duel, by: &Use) -> bool {
    answers(duel, by, |kind| matches!(kind, Kind::Spell(_)))
}

fn answers_opponent(duel: &Duel, by: &Use) -> bool {
    duel.answered(by).is_some_and(|link| link.by.user != by.user)
}

/// Whether it answers the opponent's card with this name.
fn answers_their(duel: &Duel, by: &Use, name: &str) -> bool {
    answers_spell(duel, by) && answers_opponent(duel, by) && duel.answered(by).is_some_and(|link| duel.name(link.by.card) == name)
}
