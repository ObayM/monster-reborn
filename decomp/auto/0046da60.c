#include "../decomp.h"

/* draws a list of up to 10 item slots (two display modes) through the device in arg1 */
static int32_t SlotCount_46da60(uint8_t *a) {
    uint32_t b = FIELD(uint32_t, a, 0xe4);
    uint32_t e = FIELD(uint32_t, a, 0xe8);
    if (b != 0 && (int32_t)((e - b) & 0xfffffff0u) > 0xa0)
        return 10;
    if (FIELD(uint32_t, a, 0xe4) == 0)
        return 0;
    return ((int32_t)(e - b)) >> 4;
}

#define VT46(obj, idx) (((uint32_t *)FIELD(uint32_t, (obj), 0))[(idx)])

GAME_FN(0x46da60, THISCALL, void, Gui_DrawSlots_46da60, (uint8_t *self, uint8_t *dev, int32_t mode)) {
    uint32_t rect[4];
    rect[0] = 0;
    rect[1] = 0;
    rect[2] = GAME_VAR(uint32_t, 0x5db698) + 0xb5;
    rect[3] = 600;

    if (mode == 0) {
        uint8_t *q = self + 0x86c;
        int32_t off = 0;
        int32_t y = 0;
        uint8_t *p = self + 0x11a8;
        int32_t idx = 0;
        for (;;) {
            uint8_t *a = FIELD(uint8_t *, self, 0x228);
            if (SlotCount_46da60(a) <= idx) break;
            uint8_t *item = FIELD(uint8_t *, FIELD(uint8_t *, FIELD(uint8_t *, a, 0x54) + off, 4), 0);
            item = FIELD(uint8_t *, FIELD(uint8_t *, a, 0x54), off + 4);
            uint32_t val = FIELD(uint32_t, item, 0x50);
            uint32_t yy = y + GAME_VAR(uint32_t, 0x5db69c) + 9;
            uint32_t xx = GAME_VAR(uint32_t, 0x5db698) + 0x2b;
            CALL_THIS(VT46(dev, 0x13), dev, q, xx, yy, 0, 0, rect);
            if ((uint16_t)CALL_CDECL(0x402740, val) < 7) {
                FIELD(uint32_t, p, -4) = GAME_VAR(uint32_t, 0x5db698) + 0x2a;
                FIELD(uint32_t, p, 0) = y + GAME_VAR(uint32_t, 0x5db69c) + 0x1c;
                FIELD(uint32_t, p, 0x86c) = GAME_VAR(uint32_t, 0x5db698) + 0x48;
                FIELD(uint32_t, p, 0x870) = y + GAME_VAR(uint32_t, 0x5db69c) + 0x1c;
                CALL_THIS(VT46(p - 0xa4, 3), p - 0xa4, dev);
                CALL_THIS(VT46(p + 0x7cc, 3), p + 0x7cc, dev);
                uint8_t *e = self + 0x11c;
                uint32_t r = CALL_THIS(0x417f40, e, 4);
                CALL_THIS(VT46(dev, 2), dev, r, GAME_VAR(uint32_t, 0x5db698) + 0x42,
                          y + GAME_VAR(uint32_t, 0x5db69c) + 0x1c, 0, 0, 0);
                CALL_THIS(VT46(p + 0x211c, 3), p + 0x211c, dev);
                uint32_t v = 5;
                uint8_t *o = FIELD(uint8_t *, e, 0x50);
                CALL_THIS(VT46(o, 0), o, &v);
                CALL_THIS(VT46(e, 2), e, v, 0xffffffff);
                FIELD(uint32_t, FIELD(uint8_t *, e, 0x28), v * 4) = 0;
                uint32_t x2 = GAME_VAR(uint32_t, 0x5db698) + 0x8e;
                uint32_t y2 = y + GAME_VAR(uint32_t, 0x5db69c) + 0x1b;
                uint32_t it2 = FIELD(uint32_t, FIELD(uint8_t *, e, 0x60), v * 8 + 4);
                CALL_THIS(VT46(dev, 2), dev, it2, x2, y2, 0, 0, 0);
            }
            CALL_THIS(VT46(p + 0x103c, 3), p + 0x103c, dev);
            if (FIELD(uint8_t, p, 0x1958) != 0) {
                CALL_THIS(VT46(p + 0x18ac, 3), p + 0x18ac, dev);
            }
            off += 0x10;
            q += 0xdc;
            idx++;
            y += 0x37;
            p += 0xd8;
        }
    } else if (mode == 1) {
        int32_t idx = 0;
        int32_t y = 0;
        int32_t off = 0;
        uint8_t *p = self + 0x11a8;
        for (;;) {
            uint8_t *a = FIELD(uint8_t *, self, 0x228);
            if (SlotCount_46da60(a) <= idx) break;
            uint8_t *item = FIELD(uint8_t *, FIELD(uint8_t *, a, 0x54), off + 4);
            if ((uint16_t)CALL_CDECL(0x402740, FIELD(uint32_t, item, 0x50)) < 7) {
                FIELD(uint32_t, p, -4) = GAME_VAR(uint32_t, 0x5db698) + 0x2d;
                FIELD(uint32_t, p, 0) = y + GAME_VAR(uint32_t, 0x5db69c) + 0xc;
                FIELD(uint32_t, p, 0x86c) = GAME_VAR(uint32_t, 0x5db698) + 0x2d;
                FIELD(uint32_t, p, 0x870) = y + GAME_VAR(uint32_t, 0x5db69c) + 0x1c;
                CALL_THIS(VT46(p - 0xa4, 3), p - 0xa4, dev);
                CALL_THIS(VT46(p + 0x7cc, 3), p + 0x7cc, dev);
            }
            off += 0x10;
            idx++;
            y += 0x37;
            p += 0xd8;
        }
    }
}
