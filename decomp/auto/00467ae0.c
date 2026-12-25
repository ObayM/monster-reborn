#include "../decomp.h"

static uint32_t R32(uint32_t a) { return *(uint32_t *)a; }
static void W32(uint32_t a, uint32_t v) { *(uint32_t *)a = v; }
static uint32_t Vt(uint32_t obj, uint32_t off) { return *(uint32_t *)(*(uint32_t *)obj + off); }
static uint8_t KeyA(uint32_t k) { return (uint8_t)CALL(Keys_IsPressed, (uint32_t)Keys_Object, k); }
static uint8_t KeyB(uint32_t k) { return (uint8_t)CALL(Keys_IsHeld, (uint32_t)Keys_Object, k); }
static int32_t CntAt(uint32_t p) {
    uint32_t b = R32(p + 4);
    return b == 0 ? 0 : ((int32_t)(R32(p + 8) - b)) >> 4;
}
#define SELA(s) ((s) + 8 + R32((s) + 4) * 4)

/* menu cursor input handling / cursor placement */
GAME_FN(0x467ae0, THISCALL, uint32_t, DeckTable_HandleKeys, (uint32_t self)) {
    uint32_t shift = 0, changed = 0;
    uint8_t f3 = 0;
    int32_t dir = 0;
    int32_t x, y, w, h;
    int32_t a20, a24, a28, a2c;
    uint32_t g, obj, i;

    if (KeyB(0x15)) shift = 1;
    if (KeyA(0x13)) {
        if (shift == 0) { CALL(DeckTable_NextArea, self); dir = 1; }
        else { CALL(DeckTable_PrevArea, self); dir = -1; }
        changed = 1;
    }
    if (KeyA(0x1d)) {
        CALL(DeckTable_NextArea, self);
        changed = 1;
    } else if (KeyA(0x1b)) {
        CALL(DeckTable_PrevArea, self);
        changed = 1;
    }
    if (KeyA(0x19)) {
        if (R32(self + 4) == 4) W32(self + 4, 1);
        CALL(TrunkPanel_Toggle, R32(ADDR(TrunkPanel_Current)));
    }
    if (R32(R32(ADDR(Keys_Object)) + 0x9f8) == 0)
        W32(self + 0x1b8, (R32(self + 0x1b8) + 1) & 0xff);
    else
        W32(self + 0x1b8, 0);
    if ((int32_t)R32(self + 0x1b8) > 0xc) {
        f3 = 1;
        W32(self + 0x1b8, 9);
    }

top:
    switch (R32(self + 4)) {
    case 0: {
        uint32_t base;
        if (KeyA(4) || KeyA(2) || (f3 && (KeyB(4) || KeyB(2)))) {
            changed = 1;
            W32(SELA(self), R32(SELA(self)) + 1);
            W32(SELA(self), (uint32_t)((int32_t)R32(SELA(self)) % 3));
        }
        if (KeyA(1) || KeyA(3) || (f3 && (KeyB(1) || KeyB(3)))) {
            uint32_t t = R32(SELA(self));
            W32(SELA(self), t - 1);
            if (t == 0) W32(SELA(self), 2);
        } else if (!changed) {
            return 0;
        }
        if (R32(self + 0x8ec) == 1) {
            base = R32(ADDR(SideDeck_Current)) + 0x1148;
        } else {
            uint32_t s = R32(self + 8);
            if (s == 0) base = R32(ADDR(DeckEdit_Current)) + 0x6040;
            else if (s == 1) base = R32(ADDR(DeckEdit_Current)) + 0x6108;
            else if (s == 2) base = R32(ADDR(DeckEdit_Current)) + 0x5f78;
            else return 0;
        }
        obj = CALL(ImageList_Get, base + 0x10, 0);
        CALL_THIS(Vt(obj, 0x38), obj, (uint32_t)&w, (uint32_t)&h);
        x = (int32_t)R32(base + 0xac) + w / 2;
        y = (int32_t)R32(base + 0xb4) + h / 2;
        CALL(PointerGlide_Start, R32(ADDR(Pointer_Object)), x, y);
        return 0;
    }
    case 1: {
        int32_t L20 = (int32_t)R32(self + 0x1c);
        int32_t L18 = (int32_t)R32(self + 0xc);
        uint32_t p = (uint32_t)(L20 + 2) * 16 + self;
        uint32_t b = R32(p + 4);
        if (b != 0 && (((int32_t)(R32(p + 8) - b)) >> 4) != 0) {
            if (KeyA(4) || (f3 && KeyB(4))) {
                int32_t cnt;
                W32(SELA(self), R32(SELA(self)) + 1);
                cnt = CntAt((uint32_t)((int32_t)R32(self + 0x1c) + 2) * 16 + R32(ADDR(DeckTable_Current)));
                changed = 1;
                W32(SELA(self), R32(SELA(self)) % (uint32_t)cnt);
            }
            if (KeyA(3) || (f3 && KeyB(3))) {
                uint32_t t = R32(SELA(self));
                W32(SELA(self), t - 1);
                if (t == 0) {
                    int32_t cnt = CntAt((uint32_t)((int32_t)R32(self + 0x1c) + 2) * 16 + R32(ADDR(DeckTable_Current)));
                    W32(SELA(self), (uint32_t)(cnt - 1));
                }
                changed = 1;
            }
        }
        if (KeyA(1) || (f3 && KeyB(1))) {
            W32(SELA(self), R32(SELA(self)) - R32(self + 0x1b4));
            if ((int32_t)R32(SELA(self)) < 0) {
                W32(self + 0x1c, (uint32_t)(((int32_t)R32(self + 0x1c) + 2) % 3));
                W32(SELA(self), 0);
            }
            i = 0;
            for (;;) {
                int32_t c = (int32_t)R32(self + 0x1c);
                uint32_t q = (uint32_t)(c + 2) * 16 + R32(ADDR(DeckTable_Current));
                uint32_t bb = R32(q + 4);
                if (bb != 0 && ((R32(q + 8) - bb) & 0xfffffff0u) != 0) break;
                i++;
                W32(self + 0x1c, (uint32_t)((c + 2) % 3));
                if (!(i < 3)) break;
            }
            if (i != 3) changed = 1;
        }
        {
            int go = 0;
            if (KeyA(2) || (f3 && KeyB(2))) {
                int32_t c, cnt;
                W32(SELA(self), R32(SELA(self)) + R32(self + 0x1b4));
                c = (int32_t)R32(self + 0x1c);
                cnt = CntAt((uint32_t)(c + 2) * 16 + R32(ADDR(DeckTable_Current)));
                if (!((int32_t)R32(SELA(self)) < cnt)) {
                    W32(self + 0x1c, (uint32_t)((c + 1) % 3));
                    W32(SELA(self), 0);
                }
                i = 0;
                for (;;) {
                    int32_t c2 = (int32_t)R32(self + 0x1c);
                    uint32_t q = (uint32_t)(c2 + 2) * 16 + R32(ADDR(DeckTable_Current));
                    uint32_t bb = R32(q + 4);
                    if (bb != 0 && ((R32(q + 8) - bb) & 0xfffffff0u) != 0) break;
                    i++;
                    W32(self + 0x1c, (uint32_t)((c2 + 1) % 3));
                    if (!(i < 3)) break;
                }
                if (i != 3) { changed = 1; go = 1; }
            }
            if (!go && !changed) return 0;
        }
        i = 0;
        for (;;) {
            int32_t c = (int32_t)R32(self + 0x1c);
            uint32_t q = (uint32_t)(c + 2) * 16 + R32(ADDR(DeckTable_Current));
            uint32_t bb = R32(q + 4);
            if (bb != 0 && ((R32(q + 8) - bb) & 0xfffffff0u) != 0) break;
            i++;
            W32(self + 0x1c, (uint32_t)((c + 1) % 3));
            if (!(i < 3)) break;
        }
        if (i == 3) {
            if (dir == -1) CALL(DeckTable_PrevArea, self);
            else if (dir == 1) CALL(DeckTable_NextArea, self);
            goto top;
        }
        if (L18 < 0) return 0;
        {
            int32_t c = (int32_t)R32(self + 0x1c);
            uint32_t edi = R32(ADDR(DeckTable_Current));
            uint32_t q = (uint32_t)(c + 2) * 16 + edi;
            uint32_t qb = R32(q + 4);
            uint32_t item;
            int32_t sel;
            int32_t cnt;
            if (qb == 0) return 0;
            cnt = ((int32_t)(R32(q + 8) - qb)) >> 4;
            if ((uint32_t)L18 >= (uint32_t)cnt) return 0;
            item = R32(R32((uint32_t)c * 16 + edi + 0x24) + (uint32_t)L18 * 16 + 4);
            if (shift != 0 && L20 == c && (uint32_t)L18 != R32(SELA(self)) && item != 0) {
                uint32_t v = 1;
                if (R32(item + 0x44) != 0) v = 0;
                W32(item + 0x44, v);
                edi = R32(ADDR(DeckTable_Current));
            }
            sel = (int32_t)R32(SELA(self));
            item = R32(R32(R32(self + 0x1c) * 16 + edi + 0x24) + (uint32_t)sel * 16 + 4);
            if (item == 0) return 0;
            if (sel < 0) return 0;
            {
                int32_t f74 = (int32_t)R32(item + 0x74);
                int32_t px = (int32_t)R32(item + 0x54);
                int32_t py = (int32_t)R32(item + 0x58);
                uint32_t arg = (f74 > 0x7f) ? R32(item + 0x14) : 0;
                obj = CALL(ImageList_Get, R32(ADDR(CardArt_MiniList)), arg);
                CALL_THIS(Vt(obj, 0x38), obj, (uint32_t)&w, (uint32_t)&h);
                x = (px - w / 2) + 2;
                y = h / 2 + py - 2;
                CALL(PointerGlide_Start, R32(ADDR(Pointer_Object)), x, y);
                return 0;
            }
        }
    }
    case 2: {
        uint32_t cur;
        if ((KeyA(4) || (f3 && KeyB(4)) || KeyA(0x18)) && (uint8_t)*(uint8_t *)(R32(ADDR(TrunkPanel_Current)) + 0x4c) != 0) {
            uint32_t gg = R32(ADDR(TrunkPanel_Current));
            int32_t v = (int32_t)R32(gg + 0x64) + (int32_t)R32(gg + 0x70);
            int32_t m = (int32_t)R32(gg + 0x6c);
            if (v >= m) v = m;
            W32(gg + 0x64, (uint32_t)v);
        }
        if ((KeyA(3) || (f3 && KeyB(3)) || KeyA(0x17)) && *(uint8_t *)(R32(ADDR(TrunkPanel_Current)) + 0x4c) != 0) {
            uint32_t gg = R32(ADDR(TrunkPanel_Current));
            int32_t v = (int32_t)R32(gg + 0x64) - (int32_t)R32(gg + 0x70);
            int32_t m = (int32_t)R32(gg + 0x68);
            if (v <= m) v = m;
            W32(gg + 0x64, (uint32_t)v);
        }
        if (KeyA(2) || (f3 && KeyB(2))) {
            W32(SELA(self), R32(SELA(self)) + 1);
            if (R32(SELA(self)) == 10) {
                W32(SELA(self), 9);
                g = R32(ADDR(TrunkPanel_Current));
                if (*(uint8_t *)(g + 0x4c) != 0) {
                    int32_t c1 = (int32_t)R32(g + 0x64);
                    int32_t c2 = (int32_t)R32(g + 0x6c);
                    W32(g + 0x64, (uint32_t)((c1 < c2) + c1));
                }
            }
            changed = 1;
        }
        if (KeyA(1) || (f3 && KeyB(1))) {
            uint32_t t = R32(SELA(self));
            W32(SELA(self), t - 1);
            if (t == 0) {
                W32(SELA(self), 0);
                g = R32(ADDR(TrunkPanel_Current));
                if (*(uint8_t *)(g + 0x4c) != 0) {
                    int32_t c1 = (int32_t)R32(g + 0x64);
                    int32_t c2 = (int32_t)R32(g + 0x68);
                    W32(g + 0x64, (uint32_t)(c1 - (c1 > c2)));
                }
            }
        } else if (!changed) {
            return 0;
        }
        cur = R32(SELA(self));
        x = (int32_t)(R32(ADDR(TrunkPanel_SlideX)) + R32(ADDR(DeckTable_ListOriginX)) + 0x14);
        y = (int32_t)(R32(ADDR(DeckTable_OriginY)) + cur * 55 + 0x1c);
        goto finish;
    }
    case 3: {
        int32_t slot = 0;
        uint32_t o, e;
        if (!KeyA(4) && !KeyA(2) && !KeyA(1) && !KeyA(3) && !changed) return 0;
        g = R32(ADDR(TrunkPanel_Current));
        e = g + 0x7b4;
        o = R32(e + 0x50);
        CALL_THIS(Vt(o, 0), o, (uint32_t)&slot);
        CALL_THIS(Vt(e, 8), e, (uint32_t)slot, 0xffffffffu);
        W32(R32(e + 0x28) + (uint32_t)slot * 4, 0);
        o = R32(R32(e + 0x60) + (uint32_t)slot * 8 + 4);
        CALL_THIS(Vt(o, 0x38), o, (uint32_t)&a2c, (uint32_t)&a28);
        o = R32(ADDR(TrunkPanel_Current)) + 0x7a4;
        CALL_THIS(Vt(o, 0x14), o, (uint32_t)&a20, (uint32_t)&a24);
        x = a20 + a2c / 2;
        y = a24 + a28 / 2;
        goto finish;
    }
    case 4: {
        int32_t slot = 0;
        uint32_t o, e, off;
        if (KeyA(4) || KeyA(2)) {
            changed = 1;
            W32(SELA(self), R32(SELA(self)) + 1);
            W32(SELA(self), (uint32_t)((int32_t)R32(SELA(self)) % 7));
        }
        if (KeyA(1) || KeyA(3)) {
            uint32_t t = R32(SELA(self));
            W32(SELA(self), t - 1);
            if (t == 0) W32(SELA(self), 6);
        } else if (!changed) {
            return 0;
        }
        off = R32(SELA(self)) * 200;
        g = R32(ADDR(TrunkPanel_Current));
        o = R32(off + g + 0x28c);
        e = off + g + 0x23c;
        CALL_THIS(Vt(o, 0), o, (uint32_t)&slot);
        CALL_THIS(Vt(e, 8), e, (uint32_t)slot, 0xffffffffu);
        W32(R32(e + 0x28) + (uint32_t)slot * 4, 0);
        o = R32(R32(e + 0x60) + (uint32_t)slot * 8 + 4);
        CALL_THIS(Vt(o, 0x38), o, (uint32_t)&a2c, (uint32_t)&a28);
        o = off + R32(ADDR(TrunkPanel_Current)) + 0x22c;
        CALL_THIS(Vt(o, 0x14), o, (uint32_t)&a20, (uint32_t)&a24);
        x = a20 + a2c / 2;
        y = a24 + a28 / 2;
        goto finish;
    }
    default:
        return 0;
    }

finish:
    CALL(PointerGlide_Start, R32(ADDR(Pointer_Object)), x, y);
    W32(R32(ADDR(DeckEdit_Current)) + 0x61d0, 0xfffffffau);
    return 0;
}
