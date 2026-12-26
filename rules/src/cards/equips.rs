use super::names::is_harpie;
use super::{upkeep, Cards};
use crate::card::{Attribute, Race};
use crate::duel::Duel;
use crate::effect::{Cost, Effect, Targets, EFFECT};
use crate::rules::{used, Duty, Equip, On, Rules};
use crate::table::Spot;
use crate::worth::Change;
use std::cmp::Ordering;

pub const CARDS: Cards = &[
    ("Dragon Treasure", equip(|duel, _, spot| duel.race(spot) == Race::Dragon, by_300)),
    ("Violet Crystal", equip(|duel, _, spot| duel.race(spot) == Race::Zombie, by_300)),
    ("Dark Energy", equip(|duel, _, spot| duel.race(spot) == Race::Fiend, by_300)),
    ("Machine Conversion Factory", equip(|duel, _, spot| duel.race(spot) == Race::Machine, by_300)),
    ("Raise Body Heat", equip(|duel, _, spot| duel.race(spot) == Race::Dinosaur, by_300)),
    ("Laser Cannon Armor", equip(|duel, _, spot| duel.race(spot) == Race::Insect, by_300)),
    ("Insect Armor with Laser Cannon", equip(|duel, _, spot| duel.race(spot) == Race::Insect, |_, _, _| Change::Add(700, 0))),
    ("Beast Fangs", equip(|duel, _, spot| duel.race(spot) == Race::Beast, by_300)),
    ("Mystical Moon", equip(|duel, _, spot| duel.race(spot) == Race::BeastWarrior, by_300)),
    ("Vile Germs", equip(|duel, _, spot| duel.race(spot) == Race::Plant, by_300)),
    ("Power of Kaishin", equip(|duel, _, spot| duel.race(spot) == Race::Aqua, by_300)),
    ("Legendary Sword", equip(|duel, _, spot| duel.race(spot) == Race::Warrior, by_300)),
    ("Follow Wind", equip(|duel, _, spot| duel.race(spot) == Race::WingedBeast, by_300)),
    ("Silver Bow and Arrow", equip(|duel, _, spot| duel.race(spot) == Race::Fairy, by_300)),
    ("Book of Secret Arts", equip(|duel, _, spot| duel.race(spot) == Race::Spellcaster, by_300)),
    ("Electro-Whip", equip(|duel, _, spot| duel.race(spot) == Race::Thunder, by_300)),
    ("Elf's Light", equip(|duel, _, spot| duel.attribute(spot) == Attribute::Light, stronger_but_open)),
    ("Bright Castle", equip(|duel, _, spot| duel.attribute(spot) == Attribute::Light, |_, _, _| Change::Add(700, 0))),
    ("Sword of Dark Destruction", equip(|duel, _, spot| duel.attribute(spot) == Attribute::Dark, stronger_but_open)),
    ("Steel Shell", equip(|duel, _, spot| duel.attribute(spot) == Attribute::Water, stronger_but_open)),
    ("Burning Spear", equip(|duel, _, spot| duel.attribute(spot) == Attribute::Fire, stronger_but_open)),
    ("Salamandra", equip(|duel, _, spot| duel.attribute(spot) == Attribute::Fire, |_, _, _| Change::Add(700, 0))),
    ("Invigoration", equip(|duel, _, spot| duel.attribute(spot) == Attribute::Earth, stronger_but_open)),
    ("Gust Fan", equip(|duel, _, spot| duel.attribute(spot) == Attribute::Wind, stronger_but_open)),
    (
        "Megamorph",
        equip(anyone, |duel, from, spot| {
            let printed = duel.card_at(spot).map_or(0, |card| duel.printed(card).attack) as i32;
            match duel[from.side].life.cmp(&duel[from.side.other()].life) {
                Ordering::Less => Change::BaseAttack(printed * 2),
                Ordering::Equal => Change::Nothing,
                Ordering::Greater => Change::BaseAttack((printed + 1) / 2),
            }
        }),
    ),
    (
        "United We Stand",
        equip(anyone, |duel, from, _| {
            let own = duel.monsters().filter(|&spot| spot.side == from.side && duel.is_face_up(spot));
            let more = own.count() as i32 * 800;
            Change::Add(more, more)
        }),
    ),
    (
        "Mage Power",
        equip(anyone, |duel, from, _| {
            let more = duel.spells().filter(|spot| spot.side == from.side).count() as i32 * 500;
            Change::Add(more, more)
        }),
    ),
    ("Mask of Brutality", Rules { standby: upkeep::<1000>(), ..equip(anyone, |_, _, _| Change::Add(1000, -1000)) }),
    ("Stim-Pack", Rules { standby: COUNT_TURNS, ..equip(anyone, |duel, from, _| Change::Add(700 - 200 * turns(duel, from), 0)) }),
    (
        "Germ Infection",
        Rules {
            standby: COUNT_TURNS,
            ..equip(|duel, _, spot| duel.race(spot) != Race::Machine, |duel, from, _| Change::Add(-300 * turns(duel, from), 0))
        },
    ),
    (
        "Dragonic Attack",
        Rules {
            makes: Some(|duel, from, spot| (duel.equipped(from) == Some(spot)).then_some(Race::Dragon)),
            ..equip(|duel, from, spot| duel.race_without(spot, from) == Race::Warrior, |_, _, _| Change::Add(500, 500))
        },
    ),
    (
        "Lightning Blade",
        Rules {
            change: Some(|duel, _, spot| if duel.attribute(spot) == Attribute::Water { Change::Add(-500, 0) } else { Change::Nothing }),
            ..equip(|duel, _, spot| duel.race(spot) == Race::Warrior, |_, _, _| Change::Add(800, 0))
        },
    ),
    ("Cyber Shield", equip(|duel, _, spot| is_harpie(duel, spot), |_, _, _| Change::Add(500, 0))),
    (
        "7 Completed",
        equip_and_ask(
            Targets::Option(2),
            |duel, _, spot| duel.race(spot) == Race::Machine,
            |duel, from, _| match duel.state(from) {
                Some(state) if state.option == 1 => Change::Add(0, 700),
                _ => Change::Add(700, 0),
            },
        ),
    ),
    (
        "Scroll of Bewitchment",
        equip_and_ask(
            Targets::Ask(|duel, by| {
                let now = duel.target(by).map(|target| duel.attribute(target));
                let choices = Attribute::ALL.into_iter().filter(|&attribute| Some(attribute) != now).collect();
                duel.ask_attribute(by.user, by, choices, |duel, by, attribute| {
                    if let Some(state) = duel.own_state(by) {
                        state.attribute = Some(attribute);
                    }
                });
            }),
            anyone,
            |duel, from, _| duel.state(from).and_then(|state| state.attribute).map_or(Change::Nothing, Change::Attribute),
        ),
    ),
    (
        "Black Pendant",
        Rules {
            on: &[(On::LeftTable, Effect { run: |duel, by| duel.damage(by.user.other(), 500), ..EFFECT })],
            ..equip(anyone, |_, _, _| Change::Add(500, 0))
        },
    ),
    ("Axe of Despair", comes_back(AXE_BACK, |_, _, _| Change::Add(1000, 0))),
    ("Malevolent Nuzzler", comes_back(PAID_BACK, |_, _, _| Change::Add(700, 0))),
    ("Horn of Light", comes_back(PAID_BACK, |_, _, _| Change::Add(0, 800))),
    ("Horn of the Unicorn", comes_back(&[(On::LeftTable, TO_DECK_TOP)], |_, _, _| Change::Add(700, 700))),
    ("Sword of Deep-Seated", comes_back(&[(On::Buried, TO_DECK_TOP)], |_, _, _| Change::Add(500, 500))),
];

/// A card for a face-up monster that fits, and what it does to it.
pub(super) const fn equip(fits: fn(&Duel, Spot, Spot) -> bool, change: fn(&Duel, Spot, Spot) -> Change) -> Rules {
    equip_and_ask(Targets::None, fits, change)
}

/// The same with something else to decide.
const fn equip_and_ask(also: Targets, fits: fn(&Duel, Spot, Spot) -> bool, change: fn(&Duel, Spot, Spot) -> Change) -> Rules {
    Rules { equip: Some(Equip { fits, sticks: false, change }), ..used(Effect { also, ..PUT_ON }) }
}

pub(super) const PUT_ON: Effect = Effect {
    target: Targets::OnTable(|duel, by, spot| by.spot.is_some_and(|equip| duel.can_equip(equip, spot))),
    always_runs: true,
    run: |duel, by| duel.equip(by),
    ..EFFECT
};

pub(super) fn anyone(_: &Duel, _: Spot, _: Spot) -> bool {
    true
}

fn by_300(_: &Duel, _: Spot, _: Spot) -> Change {
    Change::Add(300, 300)
}

fn stronger_but_open(_: &Duel, _: Spot, _: Spot) -> Change {
    Change::Add(400, -200)
}

const COUNT_TURNS: Option<Duty> = Some(Duty {
    order: 200,
    in_graveyard: false,
    run: |duel, by| {
        let own_turn = by.user == duel.active();
        if let Some(state) = duel.own_state(by).filter(|_| own_turn) {
            state.turns += 1;
        }
    },
});

fn turns(duel: &Duel, spot: Spot) -> i32 {
    duel.state(spot).map_or(0, |state| state.turns as i32)
}

const fn comes_back(on: &'static [(On, Effect)], change: fn(&Duel, Spot, Spot) -> Change) -> Rules {
    Rules { on, ..equip(anyone, change) }
}

const TO_DECK_TOP: Effect = Effect { run: |duel, by| duel.graveyard_to_deck_top(by.card), ..EFFECT };
const PAID_BACK: &[(On, Effect)] = &[(On::LeftTable, Effect { cost: Cost::Offer(&Cost::Life(500)), ..TO_DECK_TOP })];
const AXE_BACK: &[(On, Effect)] = &[(On::LeftTable, Effect { cost: Cost::Offer(&Cost::Tribute(1, |_, _, _| true)), ..TO_DECK_TOP })];
