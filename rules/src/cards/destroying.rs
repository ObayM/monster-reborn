use super::Cards;
use crate::duel::Duel;
use crate::effect::{used, Effect, How, Moment, Rules, Targets, Use, EFFECT};
use crate::table::Spot;

pub const CARDS: Cards = &[
    (
        "Dark Hole",
        used(Effect {
            can_use: |duel, _| duel.monsters().next().is_some(),
            run: |duel, _| duel.destroy_where(|duel, spot| duel.monster(spot).is_some()),
            ..EFFECT
        }),
    ),
    (
        "Raigeki",
        used(Effect {
            can_use: |duel, by| duel[by.user.other()].has_monsters(),
            run: |duel, by| duel.destroy_where(|duel, spot| spot.side != by.user && duel.monster(spot).is_some()),
            ..EFFECT
        }),
    ),
    (
        "Mystical Space Typhoon",
        used(Effect {
            target: Targets::OnTable(|duel, by, spot| duel.spell(spot).is_some() && by.spot != Some(spot)),
            run: |duel, by| {
                if let Some(target) = duel.target(by) {
                    duel.destroy(&[target]);
                }
            },
            ..EFFECT
        }),
    ),
    (
        "Trap Hole",
        Rules {
            fits: |moment| matches!(moment, Moment::Summoned { how: How::Normal | How::Flip, .. }),
            ..used(Effect {
                can_use: |duel, by| trapped(duel, by).is_some(),
                run: |duel, by| {
                    if let Some(spot) = trapped(duel, by) {
                        duel.destroy(&[spot]);
                    }
                },
                ..EFFECT
            })
        },
    ),
];

/// Where the monster that was just summoned lies, if Trap Hole takes it.
fn trapped(duel: &Duel, by: &Use) -> Option<Spot> {
    match by.moment {
        Some(Moment::Summoned { spot, card, how: How::Normal | How::Flip }) => {
            let still_there = duel.card_at(spot) == Some(card) && duel.is_face_up(spot);
            (still_there && spot.side != by.user && duel.stats(spot).attack >= 1000).then_some(spot)
        }
        _ => None,
    }
}
