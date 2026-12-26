//! What every card does, by its name. Cards that aren't in here do nothing.
use crate::duel::Duel;
use crate::duties::UPKEEP;
use crate::effect::{Cost, Use, EFFECT};
use crate::fighting::Fighter;
use crate::question::{Ask, Choice};
use crate::rules::{Duty, Rules, NOTHING};
use crate::table::Spot;
use crate::worth::Change;

mod about_equips;
mod after_fights;
mod against_attacks;
mod against_cards;
mod against_summons;
mod boosting;
mod control;
mod costly_attacks;
mod decks;
mod destroying;
mod destroying_spells;
mod discarding;
mod equips;
mod every_turn;
mod fewer_attacks;
mod fields;
mod fighters;
mod fighting_equips;
mod forbidding;
mod from_fusion_pile;
mod fused_monsters;
mod fusions;
mod getting_cards;
mod gone_for_a_while;
mod graveyard;
mod growing;
mod hands;
mod holding_back;
mod in_standby;
mod instead_of_battle;
mod lasting;
mod leaving;
mod life;
mod names;
mod negating;
mod new_monsters;
mod next_forms;
mod own_strength;
mod own_summons;
mod positions;
mod put_on_monsters;
mod removing;
mod returning;
mod reviving;
mod rituals;
mod skipping;
mod summoning;
mod summoning_spells;
mod taking_back;
mod tokens;
mod turning_aside;
mod weaker_attackers;
mod when_summoned;
mod winning;

type Cards = &'static [(&'static str, Rules)];

const ALL: &[Cards] = &[
    about_equips::CARDS,
    after_fights::CARDS,
    against_attacks::CARDS,
    against_cards::CARDS,
    against_summons::CARDS,
    boosting::CARDS,
    control::CARDS,
    costly_attacks::CARDS,
    decks::CARDS,
    destroying::CARDS,
    destroying_spells::CARDS,
    discarding::CARDS,
    equips::CARDS,
    every_turn::CARDS,
    fewer_attacks::CARDS,
    fields::CARDS,
    fighters::CARDS,
    fighting_equips::CARDS,
    forbidding::CARDS,
    from_fusion_pile::CARDS,
    fused_monsters::CARDS,
    fusions::CARDS,
    getting_cards::CARDS,
    gone_for_a_while::CARDS,
    graveyard::CARDS,
    growing::CARDS,
    hands::CARDS,
    holding_back::CARDS,
    in_standby::CARDS,
    instead_of_battle::CARDS,
    lasting::CARDS,
    leaving::CARDS,
    life::CARDS,
    negating::CARDS,
    next_forms::CARDS,
    new_monsters::CARDS,
    own_strength::CARDS,
    own_summons::CARDS,
    positions::CARDS,
    put_on_monsters::CARDS,
    removing::CARDS,
    returning::CARDS,
    reviving::CARDS,
    rituals::CARDS,
    skipping::CARDS,
    summoning::CARDS,
    taking_back::CARDS,
    turning_aside::CARDS,
    summoning_spells::CARDS,
    tokens::CARDS,
    weaker_attackers::CARDS,
    when_summoned::CARDS,
    winning::CARDS,
];

pub(crate) fn rules_of(name: &str) -> &'static Rules {
    let known = ALL.iter().flat_map(|cards| cards.iter()).find(|(card, _)| *card == name);
    known.map_or(&NO_RULES, |(_, rules)| rules)
}

static NO_RULES: Rules = NOTHING;

pub(crate) fn has_rules(rules: &'static Rules) -> bool {
    !std::ptr::eq(rules, &NO_RULES)
}

fn cannot_attack_now(duel: &mut Duel, spot: Spot) {
    if let Some(card) = duel.card_at(spot) {
        duel.mark(&Use::new(card, spot.side, Some(spot), &EFFECT), spot, Change::NoAttack);
    }
}

/// Something a card does while it lies face up.
const fn duty(order: u8, run: fn(&mut Duel, &Use)) -> Option<Duty> {
    Some(Duty { order, in_graveyard: false, run })
}

/// Where the card lies, if it works and it's its player's turn.
fn works_in_own_turn(duel: &Duel, by: &Use) -> Option<Spot> {
    by.spot.filter(|&spot| by.user == duel.active() && duel.works(spot))
}

fn works_in_opponents_turn(duel: &Duel, by: &Use) -> bool {
    by.user != duel.active() && by.spot.is_some_and(|spot| duel.works(spot))
}

/// Whether its flip effect did something, even if it was turned down since then.
fn was_flipped(duel: &Duel, spot: Spot) -> bool {
    duel.state(spot).is_some_and(|state| state.counted != [0, 0])
}

/// The card gives itself up.
const ITSELF: Cost = Cost::Other(|duel, by| by.spot.into_iter().for_each(|spot| duel.tribute(spot)));

const HALF_THE_LIFE: Cost = Cost::Other(|duel, by| {
    let half = duel[by.user].life / 2;
    duel.lose_life(by.user, half);
});

/// Life points its player has to pay in each of their standby phases, or the card is destroyed.
const fn upkeep<const COST: u16>() -> Option<Duty> {
    duty(UPKEEP, pay_or_lose::<COST>)
}

fn pay_or_lose<const COST: u16>(duel: &mut Duel, by: &Use) {
    let Some(spot) = by.spot.filter(|_| by.user == duel.active()) else { return };
    if duel[by.user].life <= COST {
        return duel.destroy(&[spot]);
    }
    duel.ask_yes_or_no(by.user, by, move |duel, by, yes| {
        if yes {
            duel.lose_life(by.user, COST);
        } else {
            duel.destroy(&[spot]);
        }
    });
}

/// The same with one of their other monsters.
fn tribute_or_lose(duel: &mut Duel, by: &Use) {
    let Some(spot) = by.spot.filter(|_| by.user == duel.active()) else { return };
    let others: Vec<Spot> = duel.possible_tributes(by.user).into_iter().filter(|&other| other != spot).collect();
    if others.is_empty() {
        return duel.destroy(&[spot]);
    }
    duel.ask_yes_or_no(by.user, by, move |duel, by, yes| {
        if !yes {
            return duel.destroy(&[spot]);
        }
        let choices = others.iter().copied().map(Choice::Spot).chain([Choice::No]).collect();
        duel.ask_for(by.user, by, Ask::Target(choices), |duel, by, choice| match choice {
            Choice::Spot(other) => duel.tribute(other),
            _ => tribute_or_lose(duel, by),
        });
    });
}

/// The monster that beat this one stays weaker.
fn weaken_winner(duel: &mut Duel, me: &Fighter, other: &Fighter) {
    if me.is_beaten && !other.is_beaten {
        duel.mark_for_good(&me.as_use(), other.spot, Change::Add(-500, -500));
    }
}
