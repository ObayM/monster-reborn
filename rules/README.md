# rules

The rules of a duel as a Rust library, without a window, graphics or the original game. So far: drawing, summoning with tributes, setting, positions, battle, the hand limit and winning, for monsters without effects.

`Duel::legal_moves()` lists everything that can be done, `Duel::play()` does one of them, and `Duel::take_events()` tells what happened.

```sh
cargo test
cargo run --release --bin speed
```

## Checking against the original

The original game can play random duels and write them down: the table and everything that can be done at every question, and the answer. `compare` plays the same duels here and stops at the first difference.

```sh
NORMAL=1 tools/mkgamedir.sh GAME /tmp/copy DECKS=7     # random decks of normal monsters, from seed 7
cd /tmp/copy
YGO_DET=1 YGO_SCRIPT=REPO/tests/scripts/duel_long.script YGO_RIVAL_RANDOM=7 YGO_RECORD=duel.txt REPO/build/ygocore .
cargo run --release --bin compare -- GAME/Mege/bin#/card_prop.bin duel.txt
```

A recording has one question after another:

- `Q` turn, whose turn it is, phase, who is asked
- `P` for each player: life points, who attacked, flags, then hand, deck, graveyard and monsters. A card is `serial:id`
- `O` what kind of question, and every choice as `what:player:place:number`
- `T` the text on the screen, `A` the answer, `E` who won, both life points and the turn
