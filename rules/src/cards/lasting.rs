use super::Cards;
use crate::effect::{used, Rules, EFFECT};

pub const CARDS: Cards = &[("Gravity Bind", Rules { stops_attack: Some(|duel, spot| duel.stats(spot).level >= 4), ..used(EFFECT) })];
