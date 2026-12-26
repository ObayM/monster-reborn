//! Fusion monsters, the spells that make them and the one that takes them apart.
use super::fields::field;
use super::Cards;
use crate::card::{Card, Frame, Kind};
use crate::duel::{Duel, Phase, Position, Side, ZONES};
use crate::effect::{used, Act, Cost, Effect, Rules, Targets, Use, EFFECT, NOTHING};
use crate::question::{Ask, Choice};
use crate::table::{Spot, Zone};
use crate::worth::Change;

/// Every fusion monster and what it's made of.
const RECIPES: &[(&str, &[&str])] = &[
    ("Arcana Knight Joker", &["Queen's Knight", "King's Knight", "Jack's Knight"]),
    ("B. Skull Dragon", &["Summoned Skull", "Red-Eyes B. Dragon"]),
    ("Barox", &["Ryu-Kishin", "Frenzied Panda"]),
    ("Bickuribox", &["Crass Clown", "Dream Clown"]),
    ("Blue-Eyes Ultimate Dragon", &["Blue-Eyes White Dragon", "Blue-Eyes White Dragon", "Blue-Eyes White Dragon"]),
    ("Bracchio-raidus", &["Two-Headed King Rex", "Crawling Dragon #2"]),
    ("Charubin the Fire Knight", &["Monster Egg", "Hinotama Soul"]),
    ("Chimera the Flying Mythical Beast", &["Gazelle the King of Mythical Beasts", "Berfomet"]),
    ("Crimson Sunbird", &["Faith Bird", "Skull Red Bird"]),
    ("Cyber End Dragon", &["Cyber Dragon Zwei", "Cyber Dragon", "King's Knight"]),
    ("Cyber Saurus", &["Two-Headed King Rex", "Blast Juggler"]),
    ("Cyber Twin Dragon", &["Winged Dragon, Guardian of the Fortress #1", "Cyber Dragon"]),
    ("Darkfire Dragon", &["Firegrass", "Petit Dragon"]),
    ("Deepsea Shark", &["Bottom Dweller", "Tongyo"]),
    ("Drillago", &["Baby Dragon", "Alligator's Sword"]),
    ("Elemental Hero Flame Wingman", &["Elemental Hero Burstinatrix", "Elemental Hero Avian"]),
    ("Elemental Hero Thunder Giant", &["Elemental Hero Sparkman", "Elemental Hero Clayman"]),
    ("Empress Judge", &["Goblin Black Ops", "Hibikime"]),
    ("Flame Swordsman", &["Flame Manipulator", "Masaki the Legendary Swordsman"]),
    ("Flower Wolf", &["Silver Fang", "Darkworld Thorns"]),
    ("Fossil Dragon Skullgios", &["Fossil Dyna Pachicephalo", "Obsidian Dragon"]),
    ("Fossil Warrior Skullking", &["Goggle Golem", "Minomushi Warrior"]),
    ("Fusionist", &["Petit Angel", "Mystical Sheep #2"]),
    ("Gaia the Dragon Champion", &["Gaia The Fierce Knight", "Curse of Dragon"]),
    ("Gladiator Beast Essedarii", &["Gladiator Beast Andal", "Gladiator Beast Torax"]),
    ("Great Mammoth of Goldfine", &["The Snake Hair", "Dragon Zombie"]),
    ("Humanoid Worm Drake", &["Worm Drake", "Humanoid Slime"]),
    ("Kaminari Attack", &["Ocubeam", "Mega Thunderball"]),
    ("Kamionwizard", &["Mystical Elf", "Curtain of the Dark Ones"]),
    ("Karbonala Warrior", &["M-Warrior #1", "M-Warrior #2"]),
    ("Kwagar Hercules", &["Hercules Beetle", "Kuwagata Alpha"]),
    ("Labyrinth Tank", &["Giga-Tech Wolf", "Cannon Soldier"]),
    ("Master of Oz", &["Des Kangaroo", "Big Koala"]),
    ("Mavelus", &["Tyhone", "Wings of Wicked Flame"]),
    ("Meteor B. Dragon", &["Red-Eyes B. Dragon", "Meteor Dragon"]),
    ("Multiple Piece Golem", &["Big Piece Golem", "Medium Piece Golem"]),
    ("Musician King", &["Witch of the Black Forest", "Lady of Faith"]),
    ("Mystical Sand", &["Giant Soldier of Stone", "Ancient Elf"]),
    ("Pragtical", &["Trakadon", "Flame Viper"]),
    ("Punished Eagle", &["Niwatori", "Blue-Winged Crown"]),
    ("Rabid Horseman", &["Battle Ox", "Mystic Horseman"]),
    ("Rare Fish", &["Fusionist", "Enchanting Mermaid"]),
    ("Roaring Ocean Snake", &["Gear Golem the Moving Fortress", "Hyosube"]),
    ("Rose Spectre of Dunn", &["Feral Imp", "Snakeyashi"]),
    ("Skelgon", &["Blackland Fire Dragon", "The Snake Hair"]),
    ("Skull Knight", &["Tainted Wisdom", "Ancient Brain"]),
    ("Skullbird", &["Temple of Skulls", "Takuhee"]),
    ("St. Joan", &["The Forgiving Maiden", "Marie the Fallen One"]),
    ("The Last Warrior from Another Planet", &["Zombyra the Dark", "Breaker the Magical Warrior"]),
    ("Thousand Dragon", &["Baby Dragon", "Time Wizard"]),
    ("Thousand-Eyes Restrict", &["Relinquished", "Thousand-Eyes Idol"]),
    ("Twin-Headed Thunder Dragon", &["Thunder Dragon", "Thunder Dragon"]),
    ("UFOroid Fighter", &["Elemental Hero Sparkman", "UFOroid"]),
    ("Ultimate Ancient Gear Golem", &["Ancient Gear Golem", "Ancient Gear Knight"]),
    ("Warrior of Tradition", &["Beautiful Headhuntress", "Sonic Maid"]),
];

/// These can be any one of the materials.
const SUBSTITUTES: [&str; 4] = ["Versago the Destroyer", "Goddess with the Third Eye", "Elemental Hero Prisma", "Proto-Cyber Dragon"];

pub const CARDS: Cards = &[
    ("Polymerization", used(FUSE)),
    ("Super Polymerization", used(FUSE)),
    (
        "Fusion Gate",
        Rules {
            power: Some(Effect {
                can_use: |duel, by| {
                    by.user == duel.active() && matches!(duel.phase(), Phase::Main1 | Phase::Main2) && can_fuse(duel, by.user)
                },
                ..FUSE
            }),
            is_shared: true,
            ..field(|_, _, _| Change::Nothing)
        },
    ),
    ("De-Fusion", used(Effect { target: Targets::OnTable(|duel, _, spot| is_fused(duel, spot)), run: take_apart, ..EFFECT })),
    (
        "Fusion Sage",
        used(Effect {
            run: |duel, by| {
                let found = ["Polymerization", "Super Polymerization"]
                    .iter()
                    .find_map(|&name| duel.in_deck(by.user).find(|&card| duel.name(card) == name));
                if let Some(card) = found {
                    duel.deck_to_hand(by.user, card);
                }
                duel.shuffle_deck(by.user);
            },
            ..EFFECT
        }),
    ),
    (
        "Monster Eye",
        Rules {
            power: Some(Effect {
                can_use: |duel, by| duel[by.user].life >= 1000 && polymerization_buried(duel, by.user),
                cost: Cost::Other(|duel, by| duel.lose_life(by.user, 1000)),
                run: |duel, by| {
                    // the original looks for the cards with the numbers of the two spells, which are other ones
                    let find = |name| duel[by.user].graveyard.iter().rev().copied().find(|&card| duel.name(card) == name);
                    if let Some(card) = find("Giga Gagagigo").or_else(|| find("The Cheerful Coffin")) {
                        duel.graveyard_to_hand(card);
                    }
                },
                ..EFFECT
            }),
            ..NOTHING
        },
    ),
];

const FUSE: Effect = Effect {
    can_use: |duel, by| can_fuse(duel, by.user),
    run: |duel, by| {
        if !can_fuse(duel, by.user) {
            return;
        }
        let pile = duel[by.user].fusions.iter().copied().filter(|&card| materials(duel, by.user, card).is_some());
        let pile = pile.collect();
        duel.ask_card(by.user, by, pile, |duel, by, fusion| {
            if let Some(found) = materials(duel, by.user, fusion) {
                let needed: Vec<Card> = found.iter().filter_map(|&spot| duel.card_at(spot)).collect();
                pick_material(duel, by, fusion, needed, Vec::new());
            }
        });
    },
    ..EFFECT
};

fn recipe(duel: &Duel, fusion: Card) -> Option<&'static [&'static str]> {
    RECIPES.iter().find(|(name, _)| *name == duel.name(fusion)).map(|&(_, materials)| materials)
}

/// The alternate art of the dragon counts too.
fn is_material(duel: &Duel, card: Card, material: &str) -> bool {
    let name = duel.name(card);
    name == material || material == "Blue-Eyes White Dragon" && name == "Blue-Eyes Baby Dragon"
}

fn is_substitute(duel: &Duel, card: Card) -> bool {
    SUBSTITUTES.contains(&duel.name(card))
}

fn own_places(duel: &Duel, side: Side) -> impl Iterator<Item = Spot> {
    let monsters = (0..ZONES).map(Zone::Monster);
    let hand = (0..duel[side].hand.len()).map(Zone::Hand);
    monsters.chain(hand).map(move |zone| Spot { side, zone })
}

/// Where the materials for this fusion lie, if the player has them all and a zone for it.
fn materials(duel: &Duel, side: Side, fusion: Card) -> Option<Vec<Spot>> {
    if duel.printed(fusion).frame != Frame::Fusion || !duel.allows(Act::Play(fusion)) {
        return None;
    }
    let can_give = |spot: &Spot| {
        let is_beyond = spot.monster_zone().is_some() && duel.ignores_spells(*spot);
        !is_beyond && duel.card_at(*spot).is_some_and(|card| duel.allows(Act::Play(card)))
    };
    let mut found: Vec<Spot> = Vec::new();
    let mut substitutes = 0;
    for &material in recipe(duel, fusion)? {
        let free = || own_places(duel, side).filter(|spot| !found.contains(spot) && can_give(spot));
        let is = |spot: &Spot, fits: &dyn Fn(Card) -> bool| duel.card_at(*spot).is_some_and(fits);
        let named = free().find(|spot| is(spot, &|card| is_material(duel, card, material)));
        let spot = match named {
            Some(spot) => spot,
            None => {
                substitutes += 1;
                free().find(|spot| is(spot, &|card| is_substitute(duel, card)))?
            }
        };
        found.push(spot);
    }
    let has_room = duel.free_zone(side).is_some() || found.iter().any(|&spot| frees_zone(duel, spot));
    (substitutes < 2 && has_room).then_some(found)
}

fn frees_zone(duel: &Duel, spot: Spot) -> bool {
    spot.monster_zone().is_some() && duel.allows(Act::UseZone(spot))
}

fn can_fuse(duel: &Duel, side: Side) -> bool {
    duel.allows(Act::SpecialSummon(side)) && duel[side].fusions.iter().any(|&card| materials(duel, side, card).is_some())
}

/// The player picks them one by one, and can start over.
fn pick_material(duel: &mut Duel, by: &Use, fusion: Card, needed: Vec<Card>, picked: Vec<Spot>) {
    if picked.len() == needed.len() {
        return fuse(duel, by, fusion, &picked);
    }
    let mut left = needed.clone();
    let mut has_substitute = false;
    for card in picked.iter().filter_map(|&spot| duel.card_at(spot)) {
        let same = left.iter().position(|&other| is_material(duel, card, duel.name(other)));
        let is_one = is_substitute(duel, card);
        let other = || left.iter().position(|&other| is_one && is_substitute(duel, other));
        if let Some(place) = same.or_else(other) {
            left.remove(place);
        }
        has_substitute |= is_one;
    }
    let must_free = picked.is_empty() && duel.free_zone(by.user).is_none();
    let fits = |spot: &Spot| {
        let Some(card) = duel.card_at(*spot).filter(|&card| duel.allows(Act::Play(card))) else { return false };
        let is_needed =
            if is_substitute(duel, card) { !has_substitute } else { left.iter().any(|&other| is_material(duel, card, duel.name(other))) };
        is_needed && !picked.contains(spot) && (!must_free || frees_zone(duel, *spot))
    };
    let mut choices: Vec<Choice> = own_places(duel, by.user).filter(fits).map(Choice::Spot).collect();
    choices.push(Choice::No);
    duel.ask_for(by.user, by, Ask::Target(choices), move |duel, by, choice| match choice {
        Choice::Spot(spot) => pick_material(duel, by, fusion, needed.clone(), [&picked[..], &[spot]].concat()),
        _ => pick_material(duel, by, fusion, needed.clone(), Vec::new()),
    });
}

fn fuse(duel: &mut Duel, by: &Use, fusion: Card, picked: &[Spot]) {
    let banishes = duel.name(by.card) == "Fusion Gate";
    let materials: Vec<(Spot, Card)> = picked.iter().filter_map(|&spot| Some((spot, duel.card_at(spot)?))).collect();
    for (spot, card) in materials {
        if spot.monster_zone().is_some() {
            if banishes {
                duel.remove_at(spot);
            } else {
                duel.send_to_graveyard(&[spot]);
            }
        } else {
            duel.pay_toll(by.user);
            if banishes {
                duel.remove(card);
            } else {
                duel.material_to_graveyard(card);
            }
        }
    }
    duel.ask_position(by.user, by, fusion, Position::Defense, move |duel, by, position| {
        duel.special_summon(by.user, fusion, position);
        duel.summoned_properly(fusion);
    });
}

fn polymerization_buried(duel: &Duel, side: Side) -> bool {
    duel[side].graveyard.iter().any(|&card| ["Polymerization", "Super Polymerization"].contains(&duel.name(card)))
}

fn is_fused(duel: &Duel, spot: Spot) -> bool {
    let is_fusion = |card| matches!(duel.kind(card), Kind::Monster(stats) if stats.frame == Frame::Fusion);
    spot.monster_zone().is_some() && duel.is_face_up(spot) && duel.card_at(spot).is_some_and(is_fusion)
}

fn take_apart(duel: &mut Duel, by: &Use) {
    let Some(spot) = duel.target(by).filter(|&spot| is_fused(duel, spot)) else { return };
    let Some(fusion) = duel.card_at(spot) else { return };
    let was_proper = duel.was_summoned_properly(fusion);
    if !duel.return_to_deck(&[spot]) || by.user != fusion.owner || !was_proper {
        return;
    }
    let Some(found) = buried_materials(duel, by.user, fusion) else { return };
    duel.ask_yes_or_no(by.user, by, move |duel, by, yes| {
        if yes {
            duel.all_at_once();
            bring_back(duel, by, found.clone());
        }
    });
}

/// The materials in their graveyard, the last one of the recipe first.
fn buried_materials(duel: &Duel, side: Side, fusion: Card) -> Option<Vec<Card>> {
    let recipe = recipe(duel, fusion)?;
    let zones = duel.free_zones(side).count();
    if !duel.can_special_summon(side) || zones < recipe.len() {
        return None;
    }
    let can_come = |&card: &Card| duel.came_from_play(card) && duel.is_revivable(side, card);
    let mut found: Vec<Card> = Vec::new();
    let mut has_substitute = false;
    for &material in recipe.iter().rev() {
        let free = || duel[side].graveyard.iter().copied().filter(|card| !found.contains(card) && can_come(card));
        let card = match free().find(|&card| is_material(duel, card, material)) {
            Some(card) => card,
            None if !has_substitute => {
                has_substitute = true;
                free().find(|&card| is_substitute(duel, card))?
            }
            None => return None,
        };
        found.push(card);
    }
    Some(found)
}

fn bring_back(duel: &mut Duel, by: &Use, mut cards: Vec<Card>) {
    if cards.is_empty() {
        return;
    }
    let card = cards.remove(0);
    duel.ask_position(by.user, by, card, Position::Defense, move |duel, by, position| {
        duel.special_summon(by.user, card, position);
        bring_back(duel, by, cards.clone());
    });
}
