#!/usr/bin/env python3
"""rival.py GAME_DIR FOLDER [ANSWER] [--wait SECONDS]
Plays the CPU's side of a game started with YGO_RIVAL=FOLDER. Sends ANSWER (the number of an option) if given, then
waits for the next question and prints the board with every legal answer. "card NAME" prints a card's text."""
import os, re, struct, sys, time
from duelview import tables, show

PHASE = ['draw', 'standby', 'main 1', 'battle', 'main 2', 'end', '', '']
ZONE = {0: 'monster', 5: 'spell/trap', 10: 'field', 11: 'hand', 12: 'fusion deck', 13: 'deck', 14: 'graveyard', 15: 'banished'}

def text(game, want):
    names = tables(game)[0]
    read = lambda n: open(f'{game}/Mege/bin#/{n}', 'rb').read() if os.path.exists(f'{game}/Mege/bin#/{n}') else tables(game, n)
    index, desc = read('card_indxeng.bin'), read('card_desceng.bin')
    for i in range(len(names) // 64):
        name = names[i * 64:i * 64 + 64].split(b'\0')[0].decode('cp1252')
        if name and want.lower() in name.lower():
            at = struct.unpack_from('<I', index, i * 4)[0]
            print(f'{name}: {desc[at:desc.index(0, at)].decode("cp1252")}')

def question(folder):
    """seq, kind, side, turn, phase, default, prompt, notes, options as (verb, side, zone, index, card)"""
    try: lines = open(f'{folder}/ask.txt', encoding='cp1252').read().split('\n')
    except OSError: return None
    seq, kind, side, turn, phase, default = lines[0].split()
    options = [(v, *map(int, rest)) for v, *rest in (l.split() for l in lines[3:] if l)]
    return int(seq), kind, int(side), int(turn), int(phase), int(default), lines[1], lines[2], options

def answer(folder, seq, pick):
    with open(f'{folder}/answer.tmp', 'w') as f: f.write(f'{seq} {pick}\n')
    os.rename(f'{folder}/answer.tmp', f'{folder}/answer.txt')

TYPES = 'dragon zombie fiend pyro sea-serpent rock machine fish dinosaur insect beast beast-warrior plant aqua warrior winged-beast fairy spellcaster thunder reptile'.split()
ATTRIBUTES = 'light dark water fire earth wind'.split()

def plain(names, s):
    """the prompt split into its text and the labels of its buttons"""
    s = re.sub(r'<(?!BR)[^>]*>|@\d', '', s)
    s = re.sub(r'#(\d+)', lambda m: ' ' + card_name(names, int(m[1])) + ',', s)
    return [l.strip().rstrip(',') for l in re.split(r'\||<BR>', s) if l.strip()] or ['']

def card_name(names, card): return names[card * 64:card * 64 + 64].split(b'\0')[0].decode('cp1252')

def label(names, me, option, prompt=('',), buttons=0):
    verb, side, zone, index, card = option
    name = card_name(names, card) if card else 'a card'
    if verb in ('battle', 'main2', 'end', 'cancel', 'done', 'no', 'yes', 'heads', 'tails') or verb.endswith('position'): return verb
    if verb == 'type': return TYPES[index]
    if verb == 'attribute': return ATTRIBUTES[index]
    if verb == 'button': return prompt[1:][-buttons:][index] if len(prompt) > buttons else f'button {index}'
    if verb == 'pick': return f'pick {name}' + ('' if side == me else " (opponent's)")
    return f'{verb} {name} ({"my" if side == me else "their"} {ZONE.get(zone, zone)}{f" {index}" if zone < 12 and zone != 10 else ""})'

def main():
    args = sys.argv[1:]; limit = 100
    if '--wait' in args: i = args.index('--wait'); limit = float(args[i + 1]); del args[i:i + 2]
    game, folder, move = args[0], args[1], ' '.join(args[2:])
    if move.startswith('card '): return text(game, move[5:])
    cards = tables(game); last = 0
    if move:
        q = question(folder)
        if not q: sys.exit('no question is open')
        if not move.isdigit() or int(move) >= len(q[8]): sys.exit('not an option: ' + move)
        answer(folder, q[0], int(move)); last = q[0]
    end = time.time() + limit
    while time.time() < end:
        q = question(folder)
        if q and q[0] != last:
            seq, kind, side, turn, phase, default, prompt, notes, options = q
            prompt = plain(cards[0], prompt); buttons = sum(o[0] == 'button' for o in options)
            print(show(cards, open(f'{folder}/state.bin', 'rb').read(), side))
            if notes: print('\nsince your last answer:', ' '.join(plain(cards[0], notes)))
            print(f'\nquestion {seq}, turn {turn}, {PHASE[phase]}: {" ".join(prompt[:len(prompt) - buttons]) if kind != "menu" else "what now?"}')
            for i, o in enumerate(options): print(f'  {i}: {label(cards[0], side, o, prompt, buttons)}{" (default)" if i == default else ""}')
            return
        time.sleep(0.1)
    print('nothing to decide yet')

if __name__ == '__main__': main()
