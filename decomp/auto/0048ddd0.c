#include "../decomp.h"

/* scans on-screen items for the current point, updates the selected index, and triggers the selection sound */
GAME_FN(0x48ddd0, THISCALL, uint32_t, sub_48ddd0_48ddd0, (uint8_t *self)) {
    uint32_t v = GAME_VAR(uint32_t, 0x5f2fb4);
    if (v < 0x10u)
        return v;

    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *g = (uint8_t *)(uint32_t)GAME_VAR(uint32_t, 0x5f33e4);

    if (FIELD(uint8_t, g, 0x40) != 0) {
        uint32_t a = FIELD(uint32_t, g, 0x4c);
        uint32_t b = FIELD(uint32_t, g, 0x44);
        uint32_t c = FIELD(uint32_t, g, 0x50);
        uint32_t d = FIELD(uint32_t, g, 0x48);
        FIELD(uint32_t, frame, 0x08) = a + b;
        FIELD(uint32_t, frame, 0x0c) = c + d;
    } else {
        uint32_t op = FIELD(uint32_t, self, 0x0c);
        uint8_t *obj = (uint8_t *)(op + 0x248u);
        uint32_t vt = FIELD(uint32_t, obj, 0);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)vt, 4), obj,
                  (void *)(frame + 0x08), (void *)(frame + 0x0c));
    }

    uint32_t oldsel = FIELD(uint32_t, self, 0x10);
    FIELD(uint32_t, frame, 0x18) = oldsel;
    uint32_t n = FIELD(uint32_t, self, 0x18) + 1u;
    FIELD(uint32_t, self, 0x10) = 0xffffffffu;

    uint32_t i = 0;
    if ((int32_t)n > 0) {
        for (;;) {
            uint32_t idx = n + i;
            FIELD(uint32_t, frame, 0x04) = idx;

            uint32_t arr24 = FIELD(uint32_t, self, 0x24);
            uint32_t item = FIELD(uint32_t, (uint8_t *)arr24, idx * 8u + 4u);

            uint32_t obj6c = FIELD(uint32_t, self, 0x6c);
            uint32_t vt6c = FIELD(uint32_t, (uint8_t *)obj6c, 0);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)vt6c, 0), (void *)obj6c,
                      (void *)(frame + 0x04));

            uint32_t cur = FIELD(uint32_t, frame, 0x04);
            uint32_t vt1c = FIELD(uint32_t, self, 0x1c);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)vt1c, 8), (void *)(self + 0x1c),
                      cur, 0xffffffffu);

            cur = FIELD(uint32_t, frame, 0x04);
            uint32_t arr44 = FIELD(uint32_t, self, 0x44);
            FIELD(uint32_t, (uint8_t *)arr44, cur * 4u) = 0;

            cur = FIELD(uint32_t, frame, 0x04);
            uint32_t arr7c = FIELD(uint32_t, self, 0x7c);
            uint32_t obj7c = FIELD(uint32_t, (uint8_t *)arr7c, cur * 8u + 4u);
            uint32_t vt7c = FIELD(uint32_t, (uint8_t *)obj7c, 0);
            CALL_THIS(FIELD(uint32_t, (uint8_t *)vt7c, 0x38), (void *)obj7c,
                      (void *)(frame + 0x10), (void *)(frame + 0x14));

            int32_t si = (int32_t)item;
            int32_t xi = si / 1000;
            int32_t X = FIELD(int32_t, frame, 0x08);
            int32_t w = FIELD(int32_t, frame, 0x10);
            if (xi <= X && X < (int32_t)((uint32_t)xi + (uint32_t)w)) {
                int32_t yi = si % 1000;
                int32_t Y = FIELD(int32_t, frame, 0x0c);
                int32_t h = FIELD(int32_t, frame, 0x14);
                if (yi <= Y && Y < (int32_t)((uint32_t)yi + (uint32_t)h)) {
                    FIELD(uint32_t, self, 0x10) = i;
                    break;
                }
            }

            i++;
            n = FIELD(uint32_t, self, 0x18) + 1u;
            if ((int32_t)i >= (int32_t)n)
                break;
        }
    }

    uint32_t newsel = FIELD(uint32_t, self, 0x10);
    uint32_t oldsel2 = FIELD(uint32_t, frame, 0x18);
    if (newsel == oldsel2)
        return newsel;

    if (newsel > 3u) {
        FIELD(uint8_t, self, 0xb8) = 0;
        return newsel;
    }

    uint32_t p1, delay;
    if (newsel < 2u) {
        p1 = 0;
        delay = 500;
    } else {
        p1 = 1;
        delay = 100;
    }

    uint32_t res = CALL_CDECL(0x402560, newsel + 0x105eu);
    return CALL_THIS(0x48c3a0, (void *)(self + 0xa8), 0x104u, delay, res, p1, 0);
}
