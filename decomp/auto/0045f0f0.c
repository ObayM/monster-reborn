#include "../decomp.h"

#define VT_45f0f0(o, n) (((uint32_t *)*(uint32_t *)(o))[n])

/* binds slot id through this+0x60 / this+0x10, clears this[0x38][slot]; returns the slot */
static int32_t Bind_45f0f0(uint8_t *self, int32_t id) {
    volatile int32_t tmp = id;
    uint8_t *t = self + 0x10;
    uint8_t *o = FIELD(uint8_t *, self, 0x60);
    CALL_THIS(VT_45f0f0(o, 0), o, &tmp);
    CALL_THIS(VT_45f0f0(t, 2), t, (uint32_t)tmp, 0xffffffff);
    FIELD(int32_t *, self, 0x38)[tmp] = 0;
    return tmp;
}

static uint32_t Sprite_45f0f0(uint8_t *self, int32_t slot) {
    return FIELD(uint32_t, FIELD(uint8_t *, self, 0x70), slot * 8 + 4);
}

static uint32_t Tail_45f0f0(uint8_t *self, uint8_t *surf, int32_t id, int32_t off) {
    int32_t x = FIELD(int32_t, FIELD(uint8_t *, self, 0x18), off);
    int32_t tmp = Bind_45f0f0(self, id);
    uint32_t sp = Sprite_45f0f0(self, tmp);
    return CALL_THIS(VT_45f0f0(surf, 19), surf, sp, (uint32_t)(x / 1000), (uint32_t)(x % 1000), 0, 0, 0);
}

/* draws the scrolling card strip / background and the stat numbers onto a surface */
GAME_FN(0x45f0f0, THISCALL, uint32_t, Janken_DrawReels, (uint8_t *self, uint8_t *surf)) {
    volatile int32_t outP, outQ;
    uint8_t *dev = FIELD(uint8_t *, self, 0xc) + 0x248;
    int32_t mode, shift, alpha, w, v, q, idx, x, cur, icon, off, tmp, e, s, s2;
    uint32_t sp;

    CALL_THIS(VT_45f0f0(dev, 1), dev, &outP, &outQ);
    mode = FIELD(int32_t, self, 0xa0);
    shift = 0;
    alpha = 0x100;
    if (mode == 3) {
        int32_t a = FIELD(int32_t, self, 0xa8);
        int32_t ab = (a ^ (a >> 31)) - (a >> 31);
        int32_t m = (ab > 0x80) ? 0x80 : ab;
        int32_t t = 0x190 - FIELD(int32_t, self, 0xe0);
        int32_t r;
        t = (t - (t >> 31)) >> 1;
        r = (int32_t)((uint32_t)t * (uint32_t)m) * 2;
        shift = (r + ((r >> 31) & 0xff)) >> 8;
        alpha = (0x80 - m) * 2;
    }
    if (mode > 3) {
        int32_t t = 0x190 - FIELD(int32_t, self, 0xe0);
        alpha = 0;
        shift = (t - (t >> 31)) >> 1;
    }

    v = FIELD(int32_t, self, 0xb4);
    w = FIELD(int32_t, self, 0xe0);
    q = (v + ((v >> 31) & 0xff)) >> 8;
    idx = q / w;
    x = (-q) % w;
    while (x < 0x320) {
        cur = FIELD(int32_t, self, 0xc8);
        icon = (cur == idx) + 0x19;
        off = 0;
        if (idx < cur) off = shift;
        if (idx > cur) off = -shift;
        if (cur == idx && alpha < 0x100) {
            if (alpha != 0) {
                uint32_t r = CALL(ImageList_Get, self + 0x10, (uint32_t)icon);
                CALL_THIS(VT_45f0f0(surf, 6), surf, r,
                          (uint32_t)(off - FIELD(int32_t, self, 0xe0) - x + 0x320),
                          FIELD(uint32_t, self, 0xf4), (uint32_t)alpha, 0, 0, 0);
            }
        } else {
            tmp = Bind_45f0f0(self, icon);
            sp = Sprite_45f0f0(self, tmp);
            CALL_THIS(VT_45f0f0(surf, 3), surf, sp,
                      (uint32_t)(off - FIELD(int32_t, self, 0xe0) - x + 0x320),
                      FIELD(uint32_t, self, 0xf4), 0, 0, 0);
        }
        x += FIELD(int32_t, self, 0xe0);
        idx++;
    }

    v = FIELD(int32_t, self, 0xac);
    w = FIELD(int32_t, self, 0xe0);
    q = (v + ((v >> 31) & 0xff)) >> 8;
    idx = q / w;
    x = (-q) % w;
    while (x < 0x320) {
        cur = FIELD(int32_t, self, 0xc4);
        icon = (idx % 3 + 2) * 5;
        off = 0;
        if (idx < cur) off = -shift;
        if (idx > cur) off = shift;
        if (cur == idx) {
            int32_t m = FIELD(int32_t, self, 0xa0);
            int32_t fl = (m == 2 || (m == 1 && FIELD(int32_t, self, 0xb0) != 0)) ? 1 : 0;
            icon += fl + 1;
        }
        if (cur == idx && alpha < 0x100) {
            if (alpha != 0) {
                tmp = Bind_45f0f0(self, icon);
                sp = Sprite_45f0f0(self, tmp);
                CALL_THIS(VT_45f0f0(surf, 6), surf, sp, (uint32_t)(off + x),
                          FIELD(uint32_t, self, 0xfc), (uint32_t)alpha, 0, 0, 0);
            }
        } else {
            tmp = Bind_45f0f0(self, icon);
            sp = Sprite_45f0f0(self, tmp);
            CALL_THIS(VT_45f0f0(surf, 3), surf, sp, (uint32_t)(off + x),
                      FIELD(uint32_t, self, 0xfc), 0, 0, 0);
        }
        x += FIELD(int32_t, self, 0xe0);
        idx++;
    }

    mode = FIELD(int32_t, self, 0xa0);
    if (mode >= 5) {
        if (mode == 5) {
            int32_t vv = (0x80 - FIELD(int32_t, self, 0xa8)) * 2;
            e = (vv < 0) ? 0 : vv;
        } else {
            e = 0;
        }
        if (mode == 5 && FIELD(int32_t, self, 0xa8) < 0x80) {
            int32_t p200, pA, pC;
            p200 = e * 200;
            s = (p200 + ((p200 >> 31) & 0xff)) >> 8;
            pA = 200 - s;
            pC = s + 0x226;

            tmp = Bind_45f0f0(self, 0x21);
            sp = Sprite_45f0f0(self, tmp);
            CALL(Sprite_DrawRotated, surf, sp, (uint32_t)pA, FIELD(uint32_t, self, 0xf4), 0x5a, 0x10000);

            tmp = Bind_45f0f0(self, 0x21);
            sp = Sprite_45f0f0(self, tmp);
            CALL(Sprite_DrawRotated, surf, sp, (uint32_t)pA, FIELD(uint32_t, self, 0xfc), 0x5a, 0x10000);

            tmp = Bind_45f0f0(self, 0x21);
            sp = Sprite_45f0f0(self, tmp);
            CALL(Sprite_DrawRotated, surf, sp, (uint32_t)pC, FIELD(uint32_t, self, 0xf4), 0x5a, 0x10000);

            tmp = Bind_45f0f0(self, 0x21);
            sp = Sprite_45f0f0(self, tmp);
            CALL(Sprite_DrawRotated, surf, sp, (uint32_t)pC, FIELD(uint32_t, self, 0xfc), 0x5a, 0x10000);
        }

        {
            int32_t p200 = e * 200;
            int32_t x1, x2;
            s2 = (p200 + ((p200 >> 31) & 0xff)) >> 8;

            x1 = FIELD(int32_t, FIELD(uint8_t *, self, 0x18), 0x13c);
            tmp = Bind_45f0f0(self, 0x27);
            sp = Sprite_45f0f0(self, tmp);
            CALL_THIS(VT_45f0f0(surf, 2), surf, sp, (uint32_t)(-s2 - x1 / 1000),
                      FIELD(uint32_t, self, 0xf4), 0, 0, 0);

            x1 = FIELD(int32_t, FIELD(uint8_t *, self, 0x18), 0x13c);
            tmp = Bind_45f0f0(self, 0x27);
            sp = Sprite_45f0f0(self, tmp);
            CALL_THIS(VT_45f0f0(surf, 2), surf, sp, (uint32_t)(-s2 - x1 / 1000),
                      FIELD(uint32_t, self, 0xfc), 0, 0, 0);

            x2 = FIELD(int32_t, FIELD(uint8_t *, self, 0x18), 0x144);
            tmp = Bind_45f0f0(self, 0x28);
            sp = Sprite_45f0f0(self, tmp);
            CALL_THIS(VT_45f0f0(surf, 2), surf, sp,
                      (uint32_t)(s2 - x2 / 1000 + FIELD(int32_t, self, 0xf0)),
                      FIELD(uint32_t, self, 0xf4), 0, 0, 0);

            x2 = FIELD(int32_t, FIELD(uint8_t *, self, 0x18), 0x144);
            tmp = Bind_45f0f0(self, 0x28);
            sp = Sprite_45f0f0(self, tmp);
            CALL_THIS(VT_45f0f0(surf, 2), surf, sp,
                      (uint32_t)(s2 - x2 / 1000 + FIELD(int32_t, self, 0xf0)),
                      FIELD(uint32_t, self, 0xfc), 0, 0, 0);
        }
    }

    Tail_45f0f0(self, surf, 0, 0x4);
    Tail_45f0f0(self, surf, 3, 0x1c);
    Tail_45f0f0(self, surf, 2, 0x14);
    return Tail_45f0f0(self, surf, 5, 0x2c);
}
