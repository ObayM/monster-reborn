#!/usr/bin/env python3
"""rdeck.py GAMEDIR SEED: random decks for both sides of a test copy of the game, mostly cards with effects.
NORMAL=1 in the environment: only normal monsters. CARDS=name,#number,name*3,..: about half of these, at most as many of each as it
says, and the rest are normal monsters. SETS=kind*2+kind*3,..: each deck also gets three of these (by kind number) as a whole.
Fusion monsters go to the fusion deck"""
import glob, os, random, struct, sys
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from duelview import tables
T, seed = sys.argv[1], int(sys.argv[2]); random.seed(seed)
names, props = tables(T)
def table(*alts):
    for n in alts:
        try: return tables(T, n)
        except KeyError: pass
    sys.exit('no card id table')
ids = table('CARD_ID.bin', 'card_id.bin'); N = len(ids) // 2; ids = struct.unpack(f'<{N}H', ids)
name = lambda i: names[i * 64:i * 64 + 64].split(b'\0')[0].decode('cp1252')
prop = [struct.unpack_from('<I', props, i * 4)[0] for i in range(N)]
race, kind, level = (lambda i: prop[i] >> 20 & 31), (lambda i: prop[i] >> 18 & 3), (lambda i: prop[i] >> 25 & 15)
ok = [i for i in range(1, N) if name(i) and ids[i] and 'Token' not in name(i)]
mon = [i for i in ok if 1 <= race(i) <= 20]
plain, effect, fusion, ritual = ([i for i in mon if kind(i) == k] for k in range(4))
spell, trap = [i for i in ok if race(i) == 22], [i for i in ok if race(i) == 21]
poly = next(i for i in ok if name(i) == 'Polymerization')
style = random.choice(('mixed', 'mixed', 'big', 'weak'))   # big: full hands and empty decks, weak: fights that end in a draw
def deck():
    if os.environ.get('CARDS'):
        some = []
        for card in os.environ['CARDS'].split(','):
            card, _, most = card.partition('*')
            some += [int(card[1:]) if card[0] == '#' else next(i for i in ok if name(i) == card)] * int(most or 1)
        sets = os.environ['SETS'].split(',') if os.environ.get('SETS') else []; whole = {}
        for card in '+'.join(random.sample(sets, min(3, len(sets)))).split('+') if sets else []:
            k, _, most = card.partition('*'); i = next(i for i in ok if ids[i] == int(k)); whole[i] = max(whole.get(i, 0), int(most or 1))
        whole = [i for i in whole for _ in range(whole[i])]; some = [i for i in some if i not in whole]
        is_fusion = lambda i: race(i) <= 20 and kind(i) == 2
        fusions = [i for i in whole if is_fusion(i)]; some_fusions = [i for i in some if is_fusion(i)]
        fusions = (fusions + random.sample(some_fusions, len(some_fusions)))[:15] if sets else some_fusions[:15]
        some = [i for i in some if not is_fusion(i)]; whole = [i for i in whole if not is_fusion(i)]
        size = random.choice((40, 40, 40, 45)); d = whole + random.sample(some, min(len(some), max(6, random.randint(14, 26) - len(whole))))
        low, high = ([i for i in plain if (level(i) <= 4) == k and 'Forbidden One' not in name(i)] * 3 for k in (True, False))
        more = random.randint(0, 4); d += random.sample(high, more) + random.sample(low, size - len(d) - more)
        random.shuffle(d)
        return d, fusions
    if os.environ.get('NORMAL'):   # three of a card at most
        big = random.choice((34, 37, 40, 40)) if style == 'big' else random.randint(0, 14); size = 40 if style == 'big' else random.choice((40, 40, 40, 45, 60))
        small = [i for i in plain if level(i) <= 4 and 'Forbidden One' not in name(i)]   # only one of those is allowed
        if style == 'weak': small = sorted(small, key=lambda i: prop[i] >> 9 & 511)[:20]
        d = random.sample([i for i in plain if level(i) > 4] * 3, big) + random.sample(small * 3, size - big)
        random.shuffle(d)
        return d, []
    low, high = [i for i in effect if level(i) <= 4], [i for i in effect if level(i) > 4]
    d = random.sample(low, 11) + random.sample(high, 3) + random.sample([i for i in plain if level(i) <= 4], 3) + \
        random.sample(ritual, 1) + random.sample(spell, 13) + random.sample(trap, 8) + [poly]
    random.shuffle(d)
    return d, random.sample(fusion, 10)
def ydc(d, head):
    return head + b''.join(struct.pack(f'<H{len(l)}H', len(l), *[ids[i] for i in l]) for l in (*d, []))
def rewrite(path, data):
    os.remove(path); open(path, 'wb').write(data)

# system.dat: 8 bytes per 9, each byte a 9-bit symbol, with a checksum in front
E5 = [pow(b, 5, 299) for b in range(256)]; D5 = {v: b for b, v in enumerate(E5)}
def decode(s):
    v = int.from_bytes(s[4:], 'little')
    return bytearray(D5[v >> 9 * i & 511] for i in range((len(s) - 4) // 9 * 8))
def encode(p):
    v = 0
    for b in reversed(p): v = v << 9 | E5[b]
    body = v.to_bytes(len(p) // 8 * 9, 'little')
    return bytes(-(k + sum(body[i:len(p) - 4:4])) & 255 for i, k in enumerate((0x7d, 0x13, 0x8a, 0xbb))) + body

mine, cpu = deck(), deck()
sysdat = glob.glob(T + '/_drive_c/*/system.dat')[0]; p = decode(open(sysdat, 'rb').read())
for i in mine[0] + mine[1]:   # own three of each
    v = struct.unpack_from('<H', p, 0x14 + 2 * i)[0]; struct.pack_into('<H', p, 0x14 + 2 * i, v & 0xff00 | 0x4000 | max(3, v & 255))
struct.pack_into('<H', p, 0x118c, 0); struct.pack_into('<H', p, 0x118c, -sum(struct.unpack_from('<2242H', p, 8)) & 0xffff)
rewrite(sysdat, encode(p))
rewrite(T + '/deck.ydc', ydc(mine, open(T + '/deck.ydc', 'rb').read(8)))
for f in glob.glob(T + '/Mege/y/file/*.ydc'): rewrite(f, ydc(cpu, bytes.fromhex('01fc1200eb82eb3f')))
