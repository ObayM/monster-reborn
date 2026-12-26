use crate::card::{Card, CardId, Frame, Kind};
use crate::duel::Duel;
use crate::effect::Use;
use crate::table::Spot;

/// Cards that count as the same one.
const NAMESAKES: &[&[&str]] = &[
    &["Blue-Eyes White Dragon", "Blue-Eyes Baby Dragon"],
    &["Dark Magician", "Skilled Dark Magician", "Dark Eradicator Warlock"],
    &["Harpie Lady", "Cyber Harpie Lady"],
    &["Kuriboh", "Arcana Force XIV - The Temperance"],
    &["Polymerization", "Super Polymerization"],
];

pub fn same_name(duel: &Duel, a: Card, b: Card) -> bool {
    let (a, b) = (duel.name(a), duel.name(b));
    a == b || NAMESAKES.iter().any(|names| names.contains(&a) && names.contains(&b))
}

/// Whether the card here is one of those that count as the one with this name.
pub fn counts_as(duel: &Duel, spot: Spot, name: &str) -> bool {
    let is_any = |names: &&[&str]| names.contains(&name) && names.iter().any(|name| is_named(duel, spot, name));
    NAMESAKES.iter().any(is_any)
}

pub fn is_token(duel: &Duel, spot: Spot) -> bool {
    duel.card_at(spot).is_some_and(|card| duel.rules(card).is_token)
}

pub fn is_named(duel: &Duel, spot: Spot, name: &str) -> bool {
    duel.card_at(spot).is_some_and(|card| duel.name(card) == name)
}

/// Not the numbered ones, only those Cyber Shield is for.
pub fn is_harpie(duel: &Duel, spot: Spot) -> bool {
    ["Harpie Lady", "Cyber Harpie Lady", "Harpie Lady Sisters"].iter().any(|name| is_named(duel, spot, name))
}

/// Whether a toon monster lies face up here.
pub fn is_toon(duel: &Duel, spot: Spot) -> bool {
    const TOONS: [&str; 4] = ["Toon Dark Magician Girl", "Toon Gemini Elf", "Toon Summoned Skull", "Blue-Eyes Toon Dragon"];
    duel.is_face_up(spot) && TOONS.iter().any(|name| is_named(duel, spot, name))
}

/// Of the fusion and ritual monsters only these count as effect monsters.
pub fn has_effect(duel: &Duel, card: Card) -> bool {
    const ALSO: [&str; 4] =
        ["Relinquished", "Thousand-Eyes Restrict", "Chimera the Flying Mythical Beast", "The Last Warrior from Another Planet"];
    matches!(duel.kind(card), Kind::Monster(stats) if stats.frame == Frame::Effect) || ALSO.contains(&duel.name(card))
}

/// Whether what other cards say about monsters with a flip effect goes for this one.
pub fn is_flip_monster(duel: &Duel, card: CardId) -> bool {
    let info = duel.cards.info(card);
    info.name == "Wroughtweiler" || info.rules.flip.is_some() && info.name != "Dark Jeroid"
}

/// How many more of the card being used lie in its player's graveyard.
pub fn copies_in_graveyard(duel: &Duel, by: &Use) -> usize {
    duel[by.user].graveyard.iter().filter(|card| card.id == by.card.id).count()
}
