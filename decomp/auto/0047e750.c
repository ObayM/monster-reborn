#include "../decomp.h"

static inline uint32_t vfn_47e750(void *o, int i) {
    return ((uint32_t *)*(uint32_t *)o)[i];
}

/* draws the isometric tile grid / scrolls the view, then advances the scroll offset */
GAME_FN(0x47e750, THISCALL, void, IsoMap_Draw_47e750, (uint8_t *self, uint8_t *obj)) {
    int32_t base24 = FIELD(int32_t, self, 0x428);
    int32_t row = 0, rowK = 0, yoff = 0, xoff1 = 0;

    for (;;) {
        int32_t col = 0, c2 = 0, c14 = 0;
        do {
            int32_t v = FIELD(int32_t, self, 0x440);
            int32_t esi, base;
            uint32_t idx;
            if (v < 0)
                esi = v - (c14 + xoff1) / 320 + 0x100;
            else
                esi = ((c14 - xoff1) - 0xb640) / 320 - v + 0x100;

            if (esi > 0x40) {
                esi = 0x40;
                base = FIELD(int32_t, self, 0x424);
            } else if (esi < 0) {
                esi = 0;
                base = base24;
            } else if (esi >= 0x20) {
                base = FIELD(int32_t, self, 0x424);
            } else {
                base = base24;
            }
            idx = (uint32_t)col + ((uint32_t)base + (uint32_t)row + (uint32_t)base * 4u) * 10u;

            if (esi > 0x20) {
                int32_t i2 = col + (base24 + row + base24 * 4) * 10;
                if (i2 >= 0 && i2 < FIELD(int32_t, self, 0x434)) {
                    uint8_t *g = GAME_VAR(uint8_t *, 0x5f2ff4);
                    uint32_t e = ((uint32_t *)FIELD(uint32_t, self, 0x448))[i2];
                    CALL_THIS(vfn_47e750(g, 3), g, e);
                }
            }

            if ((int32_t)idx >= 0 && (int32_t)idx < FIELD(int32_t, self, 0x434)) {
                int32_t tile = ((int32_t *)FIELD(uint32_t, self, 0x448))[idx];
                int32_t w, h, halfw, halfh, cx, cy, k;
                uint32_t m;
                if (GAME_VAR(uint8_t, 0xa53ccc + (uint32_t)tile * 2) == 0)
                    tile = 0;
                w = GAME_VAR(int32_t, 0x5f3004);
                h = GAME_VAR(int32_t, 0x5f3008);
                halfw = w / 2;
                cx = xoff1 * 0 + c2 + halfw + FIELD(int32_t, self, 0x41c);
                halfh = h / 2;
                cy = yoff + halfh + FIELD(int32_t, self, 0x420);

                m = (uint32_t)esi & 0x8000003fu;
                if ((int32_t)m < 0)
                    m = ((m - 1) | 0xffffffc0u) + 1;

                if (m != 0) {
                    int32_t t1 = ((int32_t *)0xa52ee8)[((uint32_t)esi * 4u) & 0x1ff];
                    int32_t p = (int32_t)((uint32_t)t1 * (uint32_t)w) >> 16;
                    int32_t sg = p >> 31;
                    int32_t st[2];
                    int32_t t2;
                    uint8_t *g;
                    uint8_t *o50;
                    uint32_t *a28, *a60;
                    int32_t x, y;
                    st[0] = (p ^ sg) - sg;
                    st[1] = GAME_VAR(int32_t, 0x5f3008);
                    t2 = ((int32_t *)0xa52ee8)[((uint32_t)esi * 4u - 0x80u) & 0x1ff];
                    g = GAME_VAR(uint8_t *, 0x5f2ff4);
                    cy -= ((int32_t)((uint32_t)t2 << 5)) >> 16;
                    o50 = FIELD(uint8_t *, g, 0x50);
                    CALL_THIS(vfn_47e750(o50, 0), o50, &tile);
                    CALL_THIS(vfn_47e750(g, 2), g, tile, -1);
                    a28 = FIELD(uint32_t *, g, 0x28);
                    a28[tile] = 0;
                    y = cy - st[1] / 2;
                    x = cx - st[0] / 2;
                    a60 = FIELD(uint32_t *, g, 0x60);
                    CALL_THIS(vfn_47e750(obj, 3), obj, a60[tile * 2 + 1], x, y, 0, &st[0], 0);
                } else {
                    int32_t tmp;
                    uint8_t *g = GAME_VAR(uint8_t *, 0x5f2ff4);
                    uint8_t *o50;
                    uint32_t *a28, *a60;
                    int32_t x, y;
                    tmp = tile;
                    o50 = FIELD(uint8_t *, g, 0x50);
                    CALL_THIS(vfn_47e750(o50, 0), o50, &tmp);
                    CALL_THIS(vfn_47e750(g, 2), g, tmp, -1);
                    a28 = FIELD(uint32_t *, g, 0x28);
                    a28[tmp] = 0;
                    y = cy - halfh;
                    x = cx - halfw;
                    a60 = FIELD(uint32_t *, g, 0x60);
                    CALL_THIS(vfn_47e750(obj, 3), obj, a60[tmp * 2 + 1], x, y, 0, 0, 0);
                    k = rowK + col;
                    if (FIELD(int32_t, self, 0x42c) == k) {
                        uint8_t *o2, *s;
                        g = GAME_VAR(uint8_t *, 0x5f2ff4);
                        tmp = tile;
                        o50 = FIELD(uint8_t *, g, 0x50);
                        CALL_THIS(vfn_47e750(o50, 0), o50, &tmp);
                        CALL_THIS(vfn_47e750(g, 2), g, tmp, -1);
                        a28 = FIELD(uint32_t *, g, 0x28);
                        a28[tmp] = 0;
                        a60 = FIELD(uint32_t *, g, 0x60);
                        CALL_THIS(vfn_47e750(obj, 43), obj, a60[tmp * 2 + 1], x, y, 0x40, 0, 0, 0);

                        o2 = FIELD(uint8_t *, self, 0x3cc);
                        tmp = 9;
                        CALL_THIS(vfn_47e750(o2, 0), o2, &tmp);
                        s = self + 0x37c;
                        CALL_THIS(vfn_47e750(s, 2), s, tmp, -1);
                        a28 = FIELD(uint32_t *, s, 0x28);
                        a28[tmp] = 0;
                        y = yoff + FIELD(int32_t, self, 0x420) - 4;
                        x = xoff1 + FIELD(int32_t, self, 0x41c) - 4;
                        a60 = FIELD(uint32_t *, s, 0x60);
                        CALL_THIS(vfn_47e750(obj, 2), obj, a60[tmp * 2 + 1], x, y, 0, 0, 0);
                    }
                    if ((GAME_VAR(uint8_t, 0xa53ccd + (uint32_t)tile * 2) & 0x40) == 0)
                        CALL_FAST(0x47e490, self, obj, obj, k);
                }
                if (m != 0) {
                    /* non-aligned path does not reach the selection/callback section */
                }
            }

            c14 += 0x1440;
            col++;
            c2 += 0x37;
        } while (c14 < 0xca80);

        xoff1 += 0x780;
        row++;
        yoff += 0x57;
        rowK += 10;
        if (xoff1 >= 0x2580)
            break;
    }

    {
        int32_t v = FIELD(int32_t, self, 0x440);
        int32_t sgn = (v > 0) ? 1 : ((v >= 0) - 1);
        int32_t nv = v + (-sgn << 3);
        FIELD(int32_t, self, 0x440) = nv;
        if (nv == 0 && FIELD(int32_t, self, 0x424) < 0) {
            FIELD(uint8_t, self, 0x43c) = (FIELD(uint8_t, self, 0x43c) == 0);
            CALL_THIS(0x47dbb0, self);
            CALL_THIS(0x47f610, self, 0, 1);
        }
    }
}
