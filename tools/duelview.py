#!/usr/bin/env python3
"""duelview.py GAME_DIR DATA_DUMP [SIDE]
Prints a duel as text from a data_<n>_005eb000.bin dump (YGO_HEAP_DUMP). With SIDE (0 or 1), only what that player may see."""
import os, struct, sys

def tables(game, only=None):
    names = [only] if only else ['card_nameeng.bin', 'card_prop.bin']
    found = {n: open(p, 'rb').read() for n in names if os.path.exists(p := f'{game}/Mege/bin#/{n}')}
    with open(f'{game}/Mege.dat', 'rb') as f:
        f.read(8)
        for _ in range(struct.unpack('<I', f.read(4))[0]):
            raw = f.read(0x10c)
            name = bytes((x << 4 | x >> 4) & 255 for x in raw[:256]).split(b'\0')[0].decode('cp932').split('\\')[-1]
            if name in names and name not in found:
                at = f.tell(); off, size = struct.unpack('<II', raw[256:264])
                f.seek(off); found[name] = f.read(size); f.seek(at)
    return found[only] if only else [found[n] for n in names]

def show(cards, state, me=None):
    """state is the two 0xd44-byte player blocks; me (0 or 1) limits it to what that player may see"""
    names, props = cards
    num = lambda a, n=4: int.from_bytes(state[a:a + n], 'little')
    def card(i):
        p = struct.unpack_from('<I', props, i * 4)[0]
        name = names[i * 64:i * 64 + 64].split(b'\0')[0].decode('cp1252')
        return name if p >> 21 & 31 in (10, 11) else f'{name} {(p >> 9 & 511) * 10}/{(p & 511) * 10}'   # 10 trap, 11 spell
    out = []
    for side in (0, 1):
        base = side * 0xd44
        hand, deck, grave, fusion, banished = state[base + 4:base + 9]
        listed = lambda a, n: ', '.join(card(num(base + a + 4 * i) & 0xfff) for i in range(n)) or '-'
        mine = me is None or me == side
        out.append(f'{"side " + str(side) if me is None else "YOU" if mine else "OPPONENT"}: {num(base, 2)} LP, deck {deck}')
        out.append('  hand: ' + (', '.join(f'[{i}] {card(num(base + 0x6d0 + 4 * i) & 0xfff)}' for i in range(hand)) if mine else f'{hand} cards'))
        for z in range(11):
            v, flags = num(base + 0x10 + z * 0x90) & 0xfff, num(base + 0x16 + z * 0x90, 2)
            if not v: continue
            where = f'monster [{z}]' if z < 5 else f'spell/trap [{z - 5}]' if z < 10 else 'field'
            out.append(f'  {where}: {card(v) if flags & 2 or mine else "a card"}' + (' (defense)' if z < 5 and flags & 1 else '') + ('' if flags & 2 else ' (face-down)'))
        out.append('  graveyard: ' + listed(0x98c, grave))
        if banished: out.append('  banished: ' + listed(0xb08, banished))
    return '\n'.join(out)

if __name__ == '__main__':
    data = open(sys.argv[2], 'rb').read()[0xa55d64 - 0x5eb000:][:2 * 0xd44]
    print(show(tables(sys.argv[1]), data, int(sys.argv[3]) if len(sys.argv) > 3 else None))
