#include "../decomp.h"

/* sets up a dialog's buttons for a given mode, then positions a widget centered */
GAME_FN(0x473800, THISCALL, uint32_t, sub_473800_473800, (uint8_t *self, int32_t mode)) {
    uint32_t a = FIELD(uint32_t, self, 0xe4);
    uint32_t b = FIELD(uint32_t, self, 0xe0);
    uint32_t r = CALL_CDECL(0x4793d0, a, a, b);
    uint8_t *s = self + 0xdc;
    CALL_THIS(0x478450, s, r, FIELD(uint32_t, s, 8));
    FIELD(uint32_t, s, 8) = r;

    int32_t n = ((int32_t *)0x5db798)[mode];
    if (n > 0) {
        uint8_t *p = self + 0xf0;
        int32_t i = 0;
        do {
            uint32_t o = CALL_THIS(0x462590, self);
            uint32_t str = ((uint32_t *)0x5ebf78)[i + mode * 2];
            CALL_THIS(0x462430, p, str, 0x5db008, o, 0, 0);
            int32_t v = FIELD(int32_t, FIELD(uint32_t, p, 0x18), 4);
            uint32_t vt = FIELD(uint32_t, p, 0);
            int32_t x = v / 1000 + FIELD(int32_t, self, 0xa0);
            int32_t y = v % 1000 + FIELD(int32_t, self, 0xa4);
            CALL_THIS(FIELD(uint32_t, vt, 0x10), p, x, y);
            FIELD(uint32_t, p, 0xc) = 0xbbc;
            FIELD(uint8_t, p, 0xc3) = 1;
            CALL_THIS(0x4615d0, self, p);
            FIELD(uint8_t, p, 4) = 0;
            i++;
            p += 0xc8;
        } while (i < ((int32_t *)0x5db798)[mode]);
    }

    int32_t idx = 0;
    int32_t w = 0, h = 0;
    uint8_t *q = self + 0x100;
    uint32_t obj = FIELD(uint32_t, self, 0x150);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0), obj, &idx);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, q, 0), 8), q, idx, 0xffffffff);
    FIELD(uint32_t, FIELD(uint32_t, q, 0x28), idx * 4) = 0;
    uint32_t item = FIELD(uint32_t, FIELD(uint32_t, q, 0x60), idx * 8 + 4);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, item, 0), 0x38), item, &w, &h);
    int32_t px = FIELD(int32_t, self, 0x19c) + w / 2;
    int32_t py = FIELD(int32_t, self, 0x1a4) + h / 2;
    return CALL_THIS(0x47fcb0, GAME_VAR(uint32_t, 0x5f33e4), px, py);
}
