use super::destroying::{destroy_all, destroy_one};
use super::names::is_named;
use super::Cards;
use crate::card::Kind;
use crate::duel::{Duel, Phase};
use crate::effect::{Effect, Targets, Use, EFFECT};
use crate::marks::PlayerMark;
use crate::rules::{on_flip, used, Act};
use crate::table::{Spot, Zone};

pub const CARDS: Cards = &[
    ("Mystical Space Typhoon", used(destroy_one(other_spell))),
    (
        "Dust Tornado",
        used(Effect {
            run: |duel, by| {
                if let Some(target) = duel.target(by) {
                    duel.destroy(&[target]);
                }
                offer_to_set(duel, by);
            },
            ..destroy_one(|duel, by, spot| spot.side != by.user && duel.spell(spot).is_some())
        }),
    ),
    (
        "Heavy Storm",
        used(Effect {
            target: Targets::All(other_spell),
            // itself too, wherever it's its turn
            run: |duel, _| duel.destroy_where(|duel, spot| duel.spell(spot).is_some()),
            ..EFFECT
        }),
    ),
    ("Harpie's Feather Duster", used(destroy_all(|duel, by, spot| spot.side != by.user && duel.spell(spot).is_some()))),
    (
        "Bait Doll",
        used(Effect {
            target: Targets::OnTable(|duel, by, spot| spot.zone != Zone::Field && other_spell(duel, by, spot) && is_set(duel, by, spot)),
            run: |duel, by| {
                let Some(target) = duel.target(by) else { return };
                if is_set(duel, by, target) {
                    let is_spared = duel.working_link().is_some_and(|link| link.decoy.is_some());
                    if is_trap(duel, target) && !is_spared {
                        if !duel.use_set_card(target) {
                            duel.destroy(&[target]);
                        }
                    } else {
                        duel.show(|spot| spot == target);
                    }
                }
                if let Some(own) = by.spot.filter(|_| duel.is_there(by)) {
                    duel.return_to_deck(&[own]);
                    duel.shuffle_deck(by.card.owner);
                }
            },
            ..EFFECT
        }),
    ),
    ("Remove Trap", used(destroy_one(|duel, _, spot| duel.is_face_up(spot) && is_trap(duel, spot)))),
    ("Trap Master", on_flip(DESTROY_TRAP)),
    ("Toy Magician", on_flip(DESTROY_TRAP)),
    ("De-Spell", used(DESTROY_SPELL)),
    ("Brotherhood of the Fire Fist - Gorilla", on_flip(DESTROY_SPELL)),
    (
        "Tiger Dragon",
        on_flip(Effect {
            target: Targets::Each(&[is_set, is_set]),
            run: |duel, by| {
                let targets: Vec<Spot> = duel.all_targets(by).into_iter().filter(|&spot| is_set(duel, by, spot)).collect();
                duel.destroy(&targets);
            },
            ..EFFECT
        }),
    ),
    (
        "Weather Report",
        on_flip(Effect {
            can_use: |duel, by| duel.spells().any(|spot| opponents_swords(duel, by, spot)),
            run: |duel, by| {
                let turns = match duel.phase() {
                    _ if by.user != duel.active() => 1,
                    Phase::Main2 => 2,
                    _ => 0,
                };
                if duel.spells().any(|spot| opponents_swords(duel, by, spot)) {
                    duel.mark_player(by.user, PlayerMark::OneMoreBattle, turns);
                    duel.destroy_where(|duel, spot| opponents_swords(duel, by, spot));
                }
            },
            ..EFFECT
        }),
    ),
];

fn opponents_swords(duel: &Duel, by: &Use, spot: Spot) -> bool {
    spot.side != by.user && duel.is_face_up(spot) && is_named(duel, spot, "Swords of Revealing Light")
}

/// These look at a face-down card, and it stays when it's something else.
const DESTROY_TRAP: Effect = Effect {
    run: |duel, by| destroy_target_if(duel, by, true),
    ..destroy_one(|duel, by, spot| spot.zone != Zone::Field && (is_set(duel, by, spot) || is_trap(duel, spot)))
};

const DESTROY_SPELL: Effect = Effect {
    run: |duel, by| destroy_target_if(duel, by, false),
    ..destroy_one(|duel, by, spot| other_spell(duel, by, spot) && (is_set(duel, by, spot) || !is_trap(duel, spot)))
};

fn offer_to_set(duel: &mut Duel, by: &Use) {
    let can_set = |card| !duel.kind(card).is_monster() && !duel.rules(card).is_unplayable && duel.allows(Act::Play(card));
    let hand = duel[by.user].hand.iter().enumerate().filter(|(_, &card)| can_set(card));
    let cards: Vec<Spot> = hand.map(|(hand, _)| Spot { side: by.user, zone: Zone::Hand(hand) }).collect();
    if cards.is_empty() || duel[by.user].spells.iter().all(Option::is_some) {
        return;
    }
    duel.ask_yes_or_no(by.user, by, move |duel, by, yes| {
        if yes {
            duel.ask_spot(by.user, by, cards.clone(), |duel, by, spot| {
                if let Zone::Hand(hand) = spot.zone {
                    duel.set_spell(by.user, hand);
                }
            });
        }
    });
}

fn destroy_target_if(duel: &mut Duel, by: &Use, trap: bool) {
    if let Some(target) = duel.target(by).filter(|&spot| is_trap(duel, spot) == trap) {
        duel.destroy(&[target]);
    }
}

pub fn other_spell(duel: &Duel, by: &Use, spot: Spot) -> bool {
    duel.spell(spot).is_some() && by.spot != Some(spot)
}

fn is_set(duel: &Duel, _: &Use, spot: Spot) -> bool {
    duel.spell(spot).is_some_and(|spell| !spell.face_up)
}

fn is_trap(duel: &Duel, spot: Spot) -> bool {
    duel.card_at(spot).is_some_and(|card| matches!(duel.kind(card), Kind::Trap(_)))
}
