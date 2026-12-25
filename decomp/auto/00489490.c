#include "../decomp.h"

#define VT489490(obj, off) FIELD(uint32_t, FIELD(uint32_t, obj, 0), off)

/* loads the picture *slot names, clears its entry and returns the picture */
static uint32_t Pic489490(uint8_t *self, uint32_t *slot) {
    uint32_t loader = FIELD(uint32_t, self, 0x74);
    CALL_THIS(VT489490(loader, 0), loader, slot);
    CALL_THIS(VT489490(self + 0x24, 8), self + 0x24, *slot, 0xffffffffu);
    FIELD(uint32_t, FIELD(uint32_t, self, 0x4c), *slot * 4) = 0;
    return FIELD(uint32_t, FIELD(uint32_t, self, 0x84), *slot * 8 + 4);
}

/* draws one step of an animated effect through the renderer's vtable, then bumps the frame counter */
GAME_FN(0x489490, THISCALL, uint32_t, TitleScreen_DrawSubMenu, (uint8_t *self, uint32_t R, int32_t sel, uint32_t mode)) {
    uint32_t obj = R, slot, pic, k = 0;

    if (sel >= -1 && sel % 100 < 5) {
        k = 7;
    } else if (sel >= -2 && sel % 100 < 10) {
        k = 0xe;
        sel -= 5;
    }

    if (k == 0) {
        uint8_t *T = FIELD(uint8_t *, self, 0x2c);
        int32_t v = FIELD(int32_t, T, 0x114);
        int32_t extra = (int32_t)((uint32_t)sel - 10u);

        if (FIELD(uint32_t, self, 0x10) == 9)
            mode = (FIELD(uint8_t, self, 0x18) & 8) ? 0xffu : 0x100u;

        if (mode == 0x100) {
            mode = 0x22;
            pic = Pic489490(self, &mode);
            CALL_THIS(VT489490(obj, 0xc), obj, pic, v / 1000, v % 1000, 0u, 0u, 0u);

            if (extra >= 0 && extra < 2) {
                T = FIELD(uint8_t *, self, 0x2c);
                mode = (uint32_t)extra + 0x23;
                int32_t w = (int32_t)(FIELD(uint32_t, T, mode * 8 + 4) + FIELD(uint32_t, T, 0x114));
                pic = Pic489490(self, &mode);
                CALL_THIS(VT489490(obj, 0xc), obj, pic, w / 1000, w % 1000, 0u, 0u, 0u);
            }
        } else {
            slot = 0x22;
            pic = Pic489490(self, &slot);
            CALL_THIS(VT489490(obj, 0x18), obj, pic, v / 1000, v % 1000, mode, 0u, 0u, 0u);
        }
        goto done;
    }

    uint8_t *T = FIELD(uint8_t *, self, 0x2c);
    int32_t val = FIELD(int32_t, T, k * 8 + 4);

    if (mode != 0x100) {
        slot = k;
        pic = Pic489490(self, &slot);
        CALL_THIS(VT489490(obj, 0x18), obj, pic, val / 1000, val % 1000, mode, 0u, 0u, 0u);
        goto done;
    }

    slot = k;
    pic = Pic489490(self, &slot);
    CALL_THIS(VT489490(obj, 0xc), obj, pic, val / 1000, val % 1000, 0u, 0u, 0u);

    if (sel >= 0 && sel < 5) {
        uint32_t id = FIELD(uint32_t, 0x5dbd78, FIELD(uint32_t, self, 0x1c) / 3 % 10 * 4) + k + 1;
        if (FIELD(uint32_t, self, 0x10) == 9)
            id = ((~FIELD(uint32_t, self, 0x18) >> 4) & 1) + k + 5;

        int32_t val2 = FIELD(int32_t, T, k * 8 + 0xc);
        slot = id;
        pic = Pic489490(self, &slot) + 0x18;

        uint32_t rect[4];
        rect[0] = FIELD(uint32_t, pic, 0);
        rect[2] = FIELD(uint32_t, pic, 8);
        int32_t h = FIELD(int32_t, pic, 0xc);
        rect[1] = (uint32_t)((int32_t)((uint32_t)h * (uint32_t)sel) / 5);
        rect[3] = rect[1] + (uint32_t)(h / 5);

        slot = id;
        pic = Pic489490(self, &slot);
        CALL_THIS(VT489490(obj, 0xc), obj, pic, val2 / 1000, (uint32_t)(val2 % 1000) + rect[1], rect, 0u, 0u);
    }

    if (k != 0xe || FIELD(uint32_t, self, 0x10) == 5 || FIELD(uint32_t, self, 0x10) == 6)
        goto done;

    int32_t A = GAME_VAR(uint8_t, 0xa54db4) * 2;
    int32_t c3 = GAME_VAR(uint8_t, 0xa54db3) + A;
    int32_t c2 = GAME_VAR(uint8_t, 0xa54db2) + A;
    int32_t n = (c3 >= 9 ? 9 : c3) - (c3 > c2);

    T = FIELD(uint8_t *, self, 0x2c);
    int32_t X = FIELD(int32_t, T, 0xdc);
    uint32_t Y = FIELD(uint32_t, T, 0xe4);
    uint32_t x = (uint32_t)(X / 1000);

    for (int32_t i = 0; i < n; i++, x += Y) {
        slot = 0x1b;
        pic = Pic489490(self, &slot);
        CALL_THIS(VT489490(obj, 0x4c), obj, pic, x, X % 1000, 0u, 0u, 0u);
    }

    uint32_t flags = FIELD(uint32_t, self, 0x18);
    int32_t s = (int32_t)(flags * 4);
    if (s > 0x100 || FIELD(uint32_t, self, 0x10) != 3) s = 0x100;

    A = GAME_VAR(uint8_t, 0xa54db4) * 2;
    c2 = GAME_VAR(uint8_t, 0xa54db2) + A;
    c3 = GAME_VAR(uint8_t, 0xa54db3) + A;

    if (c3 < c2) {
        int32_t wave = FIELD(int32_t, ADDR(Math_Cosines), ((uint32_t)(s / 2) & 0x1ff) * 4);
        mode = ((~flags >> 4) & 1) + 0x1c;
        pic = Pic489490(self, &mode);

        int32_t D = (int32_t)(0x100u - (uint32_t)s);
        int32_t y = (int32_t)(0x10000u - (uint32_t)wave) >> 12;
        CALL_THIS(VT489490(obj, 0x48), obj, pic, (uint32_t)(X / 1000) + Y * (uint32_t)n, y + X % 1000, D, 0u, 0u, 0u);

        int32_t Z = FIELD(int32_t, FIELD(uint8_t *, self, 0x2c), 0x104);
        mode = 0x20;
        pic = Pic489490(self, &mode);
        CALL_THIS(VT489490(obj, 0x48), obj, pic, Z / 1000 + D / 2, Z % 1000, s, 0u, 0u, 0u);
    } else if (c3 > c2) {
        uint32_t id = 0x1b;
        if ((int32_t)flags < 0x100) id = ((~flags >> 4) & 1) + 0x1e;
        int32_t wave = FIELD(int32_t, ADDR(Math_Cosines), ((uint32_t)(s - 0x80) & 0x1ff) * 4);
        mode = id;
        pic = Pic489490(self, &mode);
        CALL_THIS(VT489490(obj, 0x48), obj, pic, (uint32_t)(X / 1000) + Y * (uint32_t)n, X % 1000 - (wave >> 13), s, 0u, 0u, 0u);

        int32_t Z = FIELD(int32_t, FIELD(uint8_t *, self, 0x2c), 0x10c);
        mode = 0x21;
        pic = Pic489490(self, &mode);
        int32_t D = (int32_t)(0x100u - (uint32_t)s);
        CALL_THIS(VT489490(obj, 0x48), obj, pic, Z / 1000 + D / 2, Z % 1000, s, 0u, 0u, 0u);
    }

done:
    return ++FIELD(uint32_t, self, 0x1c);
}
