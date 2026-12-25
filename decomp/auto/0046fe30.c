#include "../decomp.h"

/* sets a selection index on a widget; if changed, redraws the matching sub-rectangle via the global manager */
GAME_FN(0x46fe30, THISCALL, void, Label_SetCell, (uint8_t *self, int32_t idx)) {
    if (FIELD(uint8_t, self, 0xc0) != 0) {
        FIELD(int32_t, self, 0xa8) = idx;
        return;
    }
    if (idx != FIELD(int32_t, self, 0xa8) || FIELD(int32_t, self, 0x9c) != FIELD(int32_t, self, 0x98)) {
        uint32_t vt = FIELD(uint32_t, self, 0x10);
        uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 0x1c);
        int32_t rect[4];
        uint8_t *mgr;
        int32_t n, size, base, next;

        FIELD(int32_t, self, 0x9c) = FIELD(int32_t, self, 0x98);
        FIELD(int32_t, self, 0xa8) = idx;
        CALL_THIS(FIELD(uint32_t, vt, 0x68), self + 0x10,
                  FIELD(uint32_t, self, 0x90), FIELD(uint32_t, self, 0x94), 0);

        n = idx;
        if (idx == -1) n = 10;
        size = FIELD(int32_t, self, 0x90);
        mgr = GAME_VAR(uint8_t *, ADDR(Label_Pictures));
        base = size * n;
        next = size * (n + 1);
        rect[0] = base;
        rect[1] = 0;
        rect[2] = next;
        rect[3] = FIELD(int32_t, self, 0x94);

        *slot = FIELD(uint32_t, self, 0x98);

        {
            uint32_t obj = FIELD(uint32_t, mgr, 0x50);
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0), obj, (uint32_t)slot);
        }
        {
            uint32_t *mvt = FIELD(uint32_t *, mgr, 0);
            CALL_THIS(mvt[2], mgr, *slot, 0xffffffff);
        }
        {
            uint32_t s = *slot;
            uint32_t arr = FIELD(uint32_t, mgr, 0x28);
            FIELD(uint32_t, arr, s * 4) = 0;
        }
        {
            uint32_t s = *slot;
            uint32_t surf = FIELD(uint32_t, FIELD(uint32_t, mgr, 0x60), s * 8 + 4);
            CALL(Surface_BlitConvert, self + 0x10, surf, 0, 0, (uint32_t)rect, 0, 0);
        }
        FIELD(uint8_t, self, 0x8a) = 1;
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0x10), 0x64), self + 0x10, 0, 0);
    }
}
