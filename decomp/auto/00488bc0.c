#include "../decomp.h"

/* hit-test of the current mouse position against up to 8 rectangles; returns 0 if state is -1, 1 if state is 1, hit index+2, or -1 for no hit */
GAME_FN(0x488bc0, THISCALL, int32_t, TitleScreen_HitTestOptions, (uint8_t *self)) {
    int32_t x, y;
    int32_t idx, width, height, top, left;
    int32_t i;
    uint8_t *g = GAME_VAR(uint8_t *, ADDR(Pointer_Object));

    if (FIELD(uint8_t, g, 0x40) != 0) {
        x = FIELD(int32_t, g, 0x4c) + FIELD(int32_t, g, 0x44);
        y = FIELD(int32_t, g, 0x50) + FIELD(int32_t, g, 0x48);
    } else {
        uint8_t *obj = FIELD(uint8_t *, self, 0xc) + 0x248;
        uint32_t *vt = *(uint32_t **)obj;
        CALL_THIS(vt[1], obj, &x, &y);
    }

    if (FIELD(int32_t, self, 0x160) == -1) return 0;
    if (FIELD(int32_t, self, 0x160) == 1) return 1;

    i = 0;
    for (;;) {
        int32_t next = i + 1;
        int32_t v;
        uint8_t *o100, *o0b0, *o;
        uint32_t *vt;
        idx = next;
        v = FIELD(int32_t, FIELD(uint8_t *, self, 0xb8), next * 8 + 4);
        left = v / 1000;
        top = v % 1000;

        o100 = FIELD(uint8_t *, self, 0x100);
        vt = *(uint32_t **)o100;
        CALL_THIS(vt[0], o100, &idx);

        o0b0 = self + 0xb0;
        vt = *(uint32_t **)o0b0;
        CALL_THIS(vt[2], o0b0, idx, 0xffffffff);

        FIELD(int32_t, FIELD(uint8_t *, self, 0xd8), idx * 4) = 0;

        o = FIELD(uint8_t *, FIELD(uint8_t *, self, 0x110), idx * 8 + 4);
        vt = *(uint32_t **)o;
        CALL_THIS(vt[0x38 / 4], o, &width, &height);

        if (!((i == 5 && CALL(Trunk_HasOlderCards) == 0) ||
              x < left || x >= left + width ||
              y < top || y >= top + height)) {
            return i + 2;
        }
        i = next;
        if (!(i < 8)) return -1;
    }
}
