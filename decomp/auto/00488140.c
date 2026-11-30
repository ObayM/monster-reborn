#include "../decomp.h"

/* updates timing fields at +0x2c/+0x30 from a queried value and the second argument */
GAME_FN(0x488140, THISCALL, void, sub_488140_488140, (uint8_t *self, uint32_t a1, uint32_t a2)) {
    uint32_t A = 0, B, C;
    uint8_t *sub = self + 0x5c;
    uint32_t *obj = FIELD(uint32_t *, self, 0xac);
    CALL_THIS(((uint32_t *)*obj)[0], obj, &A);
    CALL_THIS(((uint32_t *)FIELD(uint32_t *, sub, 0))[2], sub, A, 0xffffffff);
    FIELD(uint32_t *, sub, 0x28)[A] = 0;
    {
        uint32_t *tbl = FIELD(uint32_t *, sub, 0x60);
        uint32_t *o = (uint32_t *)tbl[A * 2 + 1];
        CALL_THIS(((uint32_t *)*o)[0x38 / 4], o, &B, &C);
    }
    {
        int32_t x2 = (int32_t)((uint32_t)FIELD(int32_t, FIELD(uint8_t *, self, 0x64), 4) << 1);
        FIELD(uint32_t, self, 0x2c) = B - (uint32_t)(x2 / 1000);
    }
    {
        uint32_t m = (FIELD(uint32_t, self, 0x44) != 0) ? 0x28u : 0u;
        uint32_t v = m + a2;
        FIELD(uint32_t, self, 0x30) = (v & 1) + v;
    }
}
