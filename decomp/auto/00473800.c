#include "../decomp.h"

/* sets up a dialog's list entries for a mode, then centers a widget */
GAME_FN(0x473800, THISCALL, uint32_t, sub_473800_473800, (uint8_t *self, uint32_t mode)) {
    uint32_t byval[4];
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t a = FIELD(uint32_t, self, 0xe4);
    uint32_t b = FIELD(uint32_t, self, 0xe0);
    uint32_t r = CALL_CDECL(0x4793d0, a, a, b);

    uint8_t *s = self + 0xdc;
    CALL_THIS(0x478450, s, r, FIELD(uint32_t, s, 0x8));
    FIELD(uint32_t, s, 0x8) = r;

    FIELD(uint32_t, frame, 0x10) = 0;
    int32_t count = FIELD(int32_t, (uint8_t *)0x5db798, mode * 4u);

    if (count > 0) {
        int32_t i = 0;
        uint8_t *p = self + 0xf0;

        do {
            uint32_t o = CALL_THIS(0x462590, self);

            FIELD(uint32_t, frame, 0x14) = (uint32_t)((uint8_t *)byval);

            uint32_t table_idx = (uint32_t)i + mode * 2u;
            uint32_t str = FIELD(uint32_t, (uint8_t *)0x5ebf78, table_idx * 4u);
            CALL_THIS(0x462430, p, str, 0x5db008, o, 0, 0);

            uint32_t widget = FIELD(uint32_t, p, 0x18);
            int32_t v = FIELD(int32_t, widget, 0x4);
            int32_t q = v / 1000;
            int32_t rem = v % 1000;
            uint32_t x = FIELD(uint32_t, self, 0xa0) + (uint32_t)q;
            uint32_t y = FIELD(uint32_t, self, 0xa4) + (uint32_t)rem;

            uint32_t pvt = FIELD(uint32_t, p, 0);
            CALL_THIS(FIELD(uint32_t, pvt, 0x10), p, x, y);

            FIELD(uint32_t, p, 0xc) = 0xbbc;
            FIELD(uint8_t, p, 0xc3) = 1;
            CALL_THIS(0x4615d0, self, p);

            FIELD(uint8_t, p, 0x4) = 0;
            i++;
            FIELD(uint32_t, frame, 0x10) = (uint32_t)i;
            p += 0xc8;

            count = FIELD(int32_t, (uint8_t *)0x5db798, mode * 4u);
        } while (i < count);
    }

    FIELD(uint32_t, frame, 0x1c) = 0;

    uint32_t obj = FIELD(uint32_t, self, 0x150);
    uint32_t objvt = FIELD(uint32_t, obj, 0);
    CALL_THIS(FIELD(uint32_t, objvt, 0), obj, frame + 0x1c);

    uint32_t idx = FIELD(uint32_t, frame, 0x1c);
    uint8_t *qobj = self + 0x100;
    uint32_t qvt = FIELD(uint32_t, qobj, 0);
    CALL_THIS(FIELD(uint32_t, qvt, 0x8), qobj, idx, 0xffffffffu);

    uint32_t arr = FIELD(uint32_t, qobj, 0x28);
    FIELD(uint32_t, arr, idx * 4u) = 0;

    uint32_t items = FIELD(uint32_t, qobj, 0x60);
    uint32_t item = FIELD(uint32_t, items, idx * 8u + 4u);
    uint32_t itemvt = FIELD(uint32_t, item, 0);
    CALL_THIS(FIELD(uint32_t, itemvt, 0x38), item, frame + 0x10, frame + 0x14);

    int32_t w = FIELD(int32_t, frame, 0x10);
    int32_t h = FIELD(int32_t, frame, 0x14);
    uint32_t px = FIELD(uint32_t, self, 0x19c) + (uint32_t)(w / 2);
    uint32_t py = FIELD(uint32_t, self, 0x1a4) + (uint32_t)(h / 2);

    return CALL_THIS(0x47fcb0, GAME_VAR(uint32_t, 0x5f33e4), px, py);
}
