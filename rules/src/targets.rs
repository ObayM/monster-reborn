//! What a card is used on.
use crate::card::Card;
use crate::duel::{Duel, Position};
use crate::effect::{Fits, Target, Targets, Use};
use crate::question::{Ask, Choice, Then};
use crate::rules::Act;
use crate::table::Spot;

impl Duel {
    /// Where the first target lies, if it's still there.
    pub fn target(&self, by: &Use) -> Option<Spot> {
        self.all_targets(by).first().copied()
    }

    pub fn all_targets(&self, by: &Use) -> Vec<Spot> {
        let still_there = |target: &Target| target.spot.filter(|&spot| self.card_at(spot) == Some(target.card));
        by.targets.iter().filter_map(still_there).collect()
    }

    /// All the places the card that's being used works on.
    pub fn fitting(&self, by: &Use) -> Vec<Spot> {
        self.targets(by).iter().filter_map(|target| target.spot).collect()
    }

    pub(crate) fn has_targets(&self, by: &Use) -> bool {
        match by.effect.target {
            Targets::Each(all) => {
                let mut by = by.clone();
                while let Some(&target) = self.targets(&by).first() {
                    by.targets.push(target);
                }
                by.targets.len() == all.len()
            }
            target => !target.are_cards() || !self.targets(by).is_empty(),
        }
    }

    pub(crate) fn targets(&self, by: &Use) -> Vec<Target> {
        let on_table = |fits: Fits, is_picked| {
            let is_new = |spot| !by.targets.iter().any(|target| target.spot == Some(spot));
            let can_pick =
                |spot| if is_picked { is_new(spot) && self.allows(Act::Target(spot, by.card)) } else { self.can_try(spot, by.card) };
            let cards = self.table().filter_map(|spot| Some(Target { card: self.card_at(spot)?, spot: Some(spot) }));
            cards.filter(|target| target.spot.is_some_and(|spot| fits(self, by, spot) && can_pick(spot))).collect()
        };
        match by.effect.target {
            Targets::All(fits) => on_table(fits, false),
            Targets::OnTable(fits) | Targets::UpTo(_, fits) => on_table(fits, true),
            Targets::Each(all) => all.get(by.targets.len()).map_or(Vec::new(), |&fits| on_table(fits, true)),
            Targets::InGraveyard(fits) => {
                let cards = [by.user, by.user.other()].into_iter().flat_map(|side| self[side].graveyard.iter().copied());
                cards.filter(|&card| fits(self, by, card)).map(|card| Target { card, spot: None }).collect()
            }
            _ => Vec::new(),
        }
    }

    pub(crate) fn pick(&mut self, by: &Use, what: Targets) {
        match what {
            Targets::None | Targets::All(_) | Targets::User | Targets::Opponent => {}
            Targets::Player => self.ask(by.user, Ask::Player(by.card), Then::Player),
            Targets::Option(count) => self.ask(by.user, Ask::Option(by.card, count), Then::Option),
            Targets::Ask(ask) => ask(self, by),
            Targets::UpTo(..) => self.offer_targets(),
            Targets::Each(_) if !self.has_targets(by) => {}
            _ => self.ask_target(by),
        }
    }

    fn ask_target(&mut self, by: &Use) {
        let choices: Vec<Choice> = self.targets(by).into_iter().map(Choice::from).collect();
        if !choices.is_empty() {
            let can_pass = matches!(by.effect.target, Targets::UpTo(..));
            self.ask(by.user, Ask::Target(choices), Then::Target { can_pass });
        }
    }

    /// Asks whether the player wants to pick one more.
    pub(crate) fn offer_targets(&mut self) {
        let by = self.chain[self.picking_for].by.clone();
        if !self.targets(&by).is_empty() {
            self.ask(by.user, Ask::YesOrNo(by.card), Then::MoreTargets);
        }
    }

    pub(crate) fn pick_more_targets(&mut self, wanted: bool) {
        if wanted {
            let by = self.chain[self.picking_for].by.clone();
            self.ask_target(&by);
        }
    }

    pub(crate) fn target_picked(&mut self, choice: Choice) {
        let target = match choice {
            Choice::Spot(spot) => self.card_at(spot).map(|card| Target { card, spot: Some(spot) }),
            Choice::Card(card) => {
                self.show_in_graveyard(card);
                Some(Target { card, spot: None })
            }
            _ => None,
        };
        let by = &mut self.chain[self.picking_for].by;
        by.targets.extend(target);
        match by.effect.target {
            Targets::UpTo(most, _) if by.targets.len() < most => self.offer_targets(),
            Targets::Each(all) if by.targets.len() < all.len() => {
                let by = by.clone();
                self.ask_target(&by);
            }
            _ => {}
        }
    }

    pub fn pick_option(&mut self, option: usize) {
        self.chain[self.picking_for].by.option = option;
    }

    /// Has the user pick one of these places, if there are several.
    pub fn target_one_of(&mut self, by: &Use, spots: Vec<Spot>) {
        match spots[..] {
            [only] => self.target_picked(Choice::Spot(only)),
            _ => self.ask_target_of(by, spots),
        }
    }

    pub fn ask_target_of(&mut self, by: &Use, spots: Vec<Spot>) {
        if !spots.is_empty() {
            let choices = spots.into_iter().map(Choice::Spot).collect();
            self.ask(by.user, Ask::Target(choices), Then::Target { can_pass: false });
        }
    }

    /// These cards in graveyards are what the card being used works on.
    pub fn target_cards(&mut self, cards: Vec<Card>) {
        cards.iter().for_each(|&card| self.show_in_graveyard(card));
        self.using().targets = cards.into_iter().map(Target::from).collect();
    }

    /// A card that's used or picked from the graveyard comes to lie on top.
    pub(crate) fn show_in_graveyard(&mut self, card: Card) {
        let graveyard = &mut self[card.owner].graveyard;
        if let Some(place) = graveyard.iter().position(|&other| other == card) {
            graveyard[place..].rotate_left(1);
        }
    }

    /// Where the target lies, unless it turns the card that's being used away.
    pub fn reach_target(&mut self, by: &Use) -> Option<Spot> {
        if self.is_turned_away(by) {
            return None;
        }
        self.target(by)
    }

    /// Whether a face-down monster turns up instead of being the target. The card then does nothing.
    pub fn is_turned_away(&mut self, by: &Use) -> bool {
        let Some(target) = self.target(by) else { return false };
        let turns_away = self.rules_at(target).is_some_and(|rules| rules.turns_away) && !self.is_face_up(target);
        if !turns_away || !self.card_at(target).is_some_and(|card| self.allows(Act::Use(card))) {
            return false;
        }
        if !self.is_defending(target) {
            self.switch_to(target, Position::Set);
        }
        self.turn_up_as_it_lies(target);
        if let Some(link) = self.chain.last_mut() {
            (link.is_negated, link.is_destroyed, link.is_used_up) = (true, true, true);
        }
        true
    }
}
