# rules

The rules of a duel as a Rust library, without a window, graphics or the original game. It plays whole duels: summoning, battle, chains, answering what the other player does, and the effects of the cards in `src/cards/`. Cards that aren't in there yet can be used but do nothing.

`Duel::legal_moves()` lists everything that can be done, `Duel::play()` does one of them, and `Duel::take_events()` tells what happened. When somebody has to decide something first, `Duel::question()` says who and what.

```sh
cargo test
cargo run --release --bin speed
```

## Adding a card

A card is its name and what it does, in the file of `src/cards/` that fits best. Everything it doesn't mention does nothing.

```rust
(
    "Magic Jammer",
    used(Effect {
        can_use: |duel, by| answers(duel, by, |kind| matches!(kind, Kind::Spell(_))),
        cost: Cost::Discard(1),
        run: |duel, by| duel.negate_and_destroy(by),
        ..EFFECT
    }),
),
```

`src/effect.rs` has all the parts a card can have and the functions they're written with. The rest of the rules never names a card.

## Checking against the original

The original game can play random duels and write them down: the table and everything that can be done at every question, and the answer. `compare` plays the same duels here and stops at the first difference.

```sh
CARDS='Dark Hole,Trap Hole*3' tools/mkgamedir.sh GAME /tmp/copy DECKS=7     # random decks with these cards, from seed 7. NORMAL=1: no effects
cd /tmp/copy
YGO_DET=1 YGO_SCRIPT=REPO/tests/scripts/duel_long.script YGO_RIVAL_RANDOM=7 YGO_RECORD=duel.txt REPO/build/ygocore .
cd GAME/Mege/bin# && cargo run --release --bin compare --manifest-path REPO/rules/Cargo.toml -- card_prop.bin card_nameeng.bin /tmp/copy/duel.txt
```

A recording has one question after another:

- `Q` turn, whose turn it is, phase, who is asked
- `P` for each player: life points, who attacked, flags, then hand, deck, graveyard, monsters, and spells with the field card last. A card is `serial:id`, a monster has its attack and defense behind it
- `C` the chain
- `O` what kind of question, and every choice as `what:player:place:number`
- `T` the text on the screen, `A` the answer, `S` the new order after a shuffle
- `E` who won, both life points and the turn

The original lets you answer with a spell from the other player's hand when you point at it. That's a mistake of its screens and not a rule, so the recordings leave it out.
