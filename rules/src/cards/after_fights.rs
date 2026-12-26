use super::destroying::own_monster;
use super::Cards;
use crate::card::Card;
use crate::duel::Duel;
use crate::effect::{Effect, Targets, Use, EFFECT};
use crate::rules::{used, On, Rules, NOTHING};

/// What starts by itself in or after a fight.
pub const CARDS: Cards = &[
    ("D.D. Warrior Lady", starts(&[(On::Fought, does(|duel, _| duel.remove_fighters()))])),
    (
        "Wall of Illusion",
        starts(&[(
            On::Fought,
            Effect {
                can_use: |duel, by| duel.fight().is_some_and(|fight| Some(fight.attacker.spot) != by.spot),
                run: |duel, _| {
                    let attacker = duel.fight().map(|fight| fight.attacker);
                    if let Some(attacker) = attacker.filter(|attacker| duel.is_still_there(attacker)) {
                        duel.return_to_hand(&[attacker.spot]);
                    }
                },
                ..EFFECT
            },
        )]),
    ),
    (
        "Magician's Valkyria",
        starts(&[(
            On::Attacked,
            Effect {
                target: Targets::OnTable(|duel, by, spot| own_monster(duel, by, spot) && by.spot != Some(spot)),
                run: |duel, by| duel.target(by).into_iter().for_each(|spot| duel.redirect_attack(spot)),
                ..EFFECT
            },
        )]),
    ),
    ("Winged Kuriboh", starts(&[(On::BeatenInBattle, does(|duel, _| duel.end_battle()))])),
    ("Kuriboh", Rules { shields: true, ..NOTHING }),
    ("Arcana Force XIV - The Temperance", Rules { shields: true, ..NOTHING }),
    ("Chainsaw Insect", starts(&[(On::DealtDamage, does(|duel, by| duel.draw_cards(by.user.other(), 2)))])),
    ("Dark Magician Girl of Chaos", starts(&[(On::DealtDamage, does(|duel, by| duel.draw_cards(by.user, 1)))])),
    ("Breaker the Magician Girl", starts(&[(On::DealtDamage, does(|duel, by| duel.discard_at_random(by.user.other())))])),
    (
        "Drill Bug",
        starts(&[(
            On::DealtDamage,
            Effect {
                can_use: |duel, by| parasite(duel, by).is_some(),
                run: |duel, by| {
                    duel.ask_yes_or_no(by.user, by, |duel, by, yes| {
                        if let Some(card) = parasite(duel, by).filter(|_| yes) {
                            duel.shuffle_deck(by.user);
                            duel.deck_to_top(by.user, card);
                        }
                    });
                },
                ..EFFECT
            },
        )]),
    ),
    (
        "Robbin' Goblin",
        Rules {
            on: &[(
                On::OwnMonsterDealtDamage,
                does(|duel, by| {
                    if duel.is_there(by) {
                        duel.discard_at_random(by.user.other());
                    }
                }),
            )],
            ..used(EFFECT)
        },
    ),
];

pub const fn starts(on: &'static [(On, Effect)]) -> Rules {
    Rules { on, ..NOTHING }
}

pub const fn does(run: fn(&mut Duel, &Use)) -> Effect {
    Effect { run, ..EFFECT }
}

fn parasite(duel: &Duel, by: &Use) -> Option<Card> {
    duel.in_deck(by.user).find(|&card| duel.name(card) == "Parasite Paracide")
}
