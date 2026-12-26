use super::destroying::own_monster;
use super::names::is_named;
use super::Cards;
use crate::duel::Duel;
use crate::effect::{used, Act, Effect, Moment, Rules, Targets, Use, EFFECT};
use crate::table::Spot;

/// Cards that turn an attack or another card to a different monster.
pub const CARDS: Cards = &[
    (
        "Shift",
        used(Effect {
            can_use: |duel, by| !others_to_attack(duel, by).is_empty() || !others_for_card(duel, by).is_empty(),
            target: Targets::Ask(|duel, by| {
                let is_for_card = !others_for_card(duel, by).is_empty();
                if is_for_card && !others_to_attack(duel, by).is_empty() {
                    duel.ask_yes_or_no(by.user, by, pick_other);
                } else {
                    pick_other(duel, by, !is_for_card);
                }
            }),
            run: |duel, by| match (duel.target(by), by.option) {
                (Some(_), CARD) => duel.redirect(by, by.targets[0]),
                (Some(target), _) if duel.declared_attack().is_some() => duel.redirect_attack(target),
                _ => {}
            },
            ..EFFECT
        }),
    ),
    ("Jam Defender", Rules { power: Some(ATTACK_THE_JAM), ..used(ATTACK_THE_JAM) }),
];

const CARD: usize = 0;
const ATTACK: usize = 1;

fn pick_other(duel: &mut Duel, by: &Use, is_for_attack: bool) {
    duel.pick_option(if is_for_attack { ATTACK } else { CARD });
    let others = if is_for_attack { others_to_attack(duel, by) } else { others_for_card(duel, by) };
    duel.ask_target_of(by, others);
}

const ATTACK_THE_JAM: Effect = Effect {
    can_use: |duel, by| {
        let is_first = duel.answered(by).is_none_or(|link| link.by.card.id != by.card.id);
        is_first && attacked(by).is_some() && duel.working().any(|spot| is_other_jam(duel, by, spot))
    },
    target: Targets::OnTable(|duel, by, spot| is_other_jam(duel, by, spot) && duel.is_face_up(spot)),
    run: |duel, by| {
        let target = duel.target(by).filter(|&spot| duel.is_there(by) && duel.is_face_up(spot));
        if let Some(target) = target.filter(|_| duel.declared_attack().is_some()) {
            duel.redirect_attack(target);
        }
    },
    ..EFFECT
};

fn is_other_jam(duel: &Duel, by: &Use, spot: Spot) -> bool {
    own_monster(duel, by, spot) && is_named(duel, spot, "Revival Jam") && attacked(by) != Some(spot)
}

/// The own monster that's attacked.
fn attacked(by: &Use) -> Option<Spot> {
    match by.moment {
        Some(Moment::Attack { attacker, target }) if attacker.side != by.user => target,
        _ => None,
    }
}

/// Also when the attack goes at the player.
fn others_to_attack(duel: &Duel, by: &Use) -> Vec<Spot> {
    match by.moment {
        Some(Moment::Attack { attacker, target }) if attacker.side != by.user => {
            duel.monsters().filter(|&spot| Some(spot) != target && is_open_to(duel, by, spot)).collect()
        }
        _ => Vec::new(),
    }
}

fn is_open_to(duel: &Duel, by: &Use, spot: Spot) -> bool {
    own_monster(duel, by, spot) && duel.allows(Act::Target(spot, by.card))
}

/// The own monsters that the answered card would fit as well.
fn others_for_card(duel: &Duel, by: &Use) -> Vec<Spot> {
    let Some(link) = duel.answered(by).filter(|link| link.by.user != by.user && !duel.kind(link.by.card).is_monster()) else {
        return Vec::new();
    };
    match duel.all_targets(&link.by).first() {
        Some(&target) if own_monster(duel, by, target) => {
            duel.fitting(&link.by).into_iter().filter(|&spot| is_open_to(duel, by, spot)).collect()
        }
        _ => Vec::new(),
    }
}
