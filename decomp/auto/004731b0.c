#include "../decomp.h"

/* Per-index helper: query via obj at +0xb4, notify sub-object at +0x64, clear slot; returns the index */
static uint32_t sub_4731b0_step(uint8_t *self, uint32_t init) {
    uint32_t local = init;
    uint32_t q = FIELD(uint32_t, self, 0xb4);
    uint8_t *sub = self + 0x64;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, q, 0), 0), q, &local);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, sub, 0), 8), sub, local, 0xffffffff);
    FIELD(uint32_t, FIELD(uint32_t, sub, 0x28), local * 4) = 0;
    return local;
}

/* Scrollbar-like control: sends position messages for three indices to the given object */
GAME_FN(0x4731b0, THISCALL, uint32_t, ListScrollBar_Draw, (uint8_t *self, uint32_t obj)) {
    uint8_t *sub = self + 0x64;
    int32_t pos;
    uint32_t idx, v;
    if (FIELD(uint8_t, self, 0x3c) == 0) return 0;
    if (FIELD(int32_t, self, 0x28) == -1) {
        idx = sub_4731b0_step(self, 2);
        v = FIELD(uint32_t, FIELD(uint32_t, sub, 0x60), idx * 8 + 4);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 8), obj, v, 0x115, 0x49, 0, 0, 0);
    } else if (FIELD(int32_t, self, 0x28) == 1) {
        idx = sub_4731b0_step(self, 3);
        int32_t val = FIELD(int32_t, self, 0x4c) + FIELD(int32_t, self, 0x44) + 0x49;
        v = FIELD(uint32_t, FIELD(uint32_t, sub, 0x60), idx * 8 + 4);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 8), obj, v, 0x115, val, 0, 0, 0);
    }
    if (FIELD(int32_t, self, 0x2c) == 3) {
        pos = FIELD(int32_t, self, 0x30);
    } else {
        int32_t a = FIELD(int32_t, self, 0x4c) - FIELD(int32_t, self, 0x48);
        int32_t b = FIELD(int32_t, self, 0x54) - FIELD(int32_t, self, 0x58);
        int32_t c = FIELD(int32_t, self, 0x5c) - FIELD(int32_t, self, 0x58);
        pos = (int32_t)((c / 2 + a * b) / c);
    }
    idx = sub_4731b0_step(self, 0);
    {
        int32_t val = FIELD(int32_t, self, 0x44) + pos + 0x49;
        v = FIELD(uint32_t, FIELD(uint32_t, sub, 0x60), idx * 8 + 4);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 8), obj, v, 0x115, val, 0, 0, 0);
    }
    return 0;
}
