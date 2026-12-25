#include "../decomp.h"

/* computes timing fields +0x2c/+0x30 from queried values and the second argument */
GAME_FN(0x488140, THISCALL, uint32_t, Dialog_FitSize, (uint8_t *self, uint32_t a1, uint32_t a2)) {
    uint8_t *fr = (uint8_t *)guest_frame();
    uint8_t *sub = self + 0x5c;
    uint32_t A;
    uint32_t *obj, *vt, *tbl, *o, *p64;

    *(uint32_t *)(fr + 0x8) = 0;

    obj = FIELD(uint32_t *, self, 0xac);
    CALL_THIS(((uint32_t *)obj[0])[0], obj, fr + 0x8);

    A = *(uint32_t *)(fr + 0x8);
    vt = FIELD(uint32_t *, sub, 0);
    CALL_THIS(vt[2], sub, A, 0xffffffff);
    FIELD(uint32_t *, sub, 0x28)[A] = 0;

    tbl = FIELD(uint32_t *, sub, 0x60);
    o = (uint32_t *)tbl[A * 2 + 1];
    CALL_THIS(((uint32_t *)o[0])[0x38 / 4], o, fr + 0xc, fr + 0x10);

    p64 = FIELD(uint32_t *, self, 0x64);
    {
        uint32_t raw = FIELD(uint32_t, p64, 4);
        int32_t x2 = (int32_t)(raw << 1);
        uint32_t l1 = *(uint32_t *)(fr + 0xc);
        FIELD(uint32_t, self, 0x2c) = l1 - (uint32_t)(x2 / 1000);
    }
    {
        uint32_t m = (FIELD(uint32_t, self, 0x44) != 0) ? 0x28u : 0u;
        uint32_t v = m + a2;
        FIELD(uint32_t, self, 0x30) = (v & 1) + v;
        return v;
    }
}
