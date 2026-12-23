#!/usr/bin/env python3
"""rival_bot.py GAME_DIR FOLDER SEED: random legal answers for a YGO_RIVAL=FOLDER run, until FOLDER/stop exists"""
import sys, os, time, random
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from duelview import tables, show; from rival import question, answer, label, plain
game, folder, seed = sys.argv[1:4]; random.seed(int(seed)); cards = tables(game); last = 0
while not os.path.exists(folder + '/stop'):
    try: q = question(folder)
    except (IndexError, ValueError): continue
    if not q or q[0] == last: time.sleep(.002); continue
    try: state = open(folder + '/state.bin', 'rb').read()
    except OSError: continue
    seq, kind, side, turn, phase, default, prompt, notes, options = q
    prompt = plain(cards[0], prompt); buttons = sum(o[0] == 'button' for o in options)
    act = [i for i, o in enumerate(options) if o[0] not in ('end', 'main2', 'cancel', 'no', 'defense', 'offense')] or range(len(options))
    pick = random.choice(act if random.random() < .85 else range(len(options)))
    print(f'--- q{seq} side {side} turn {turn} phase {phase} {kind}: {" | ".join(prompt)}\n{"notes: " + " ".join(plain(cards[0], notes)) + chr(10) if notes else ""}{show(cards, state, side)}')
    for i, o in enumerate(options): print(f'{"=>" if i == pick else "  "} {i}: {label(cards[0], side, o, prompt, buttons)}')
    sys.stdout.flush(); answer(folder, seq, pick); last = seq
