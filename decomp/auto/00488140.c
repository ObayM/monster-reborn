#include "../decomp.h"

/* updates timing fields at +0x2c/+0x30 and clears per-index state */
GAME_FN(0x488140, THISCALL, void, sub_488140_488140, (uint8_t *self, uint32_t a1, uint32_t a2)) {
    uint8_t *gf = (uint8_t *)guest_frame();
    uint32_t *pA = (uint32_t *)(gf + 0x08);
    uint32_t *pB = (uint32_t *)(gf + 0x0c);
    uint32_t *pC = (uint32_t *)(gf + 0x10);
    uint8_t *sub = self + 0x5c;

    *pA = 0;
    {
        uint32_t *obj = FIELD(uint32_t *, self, 0xac);
        CALL_THIS(((uint32_t *)*obj)[0], obj, pA);
    }
    {
        uint32_t idx = *pA;
        CALL_THIS(((uint32_t *)FIELD(uint32_t *, sub, 0))[2], sub, idx, 0xffffffffu);
    }
    {
        uint32_t idx = *pA;
        FIELD(uint32_t *, sub, 0x28)[idx] = 0;
    }
    {
        uint32_t idx = *pA;
        uint32_t *tbl = FIELD(uint32_t *, sub, 0x60);
        uint32_t *o = (uint32_t *)tbl[idx * 2 + 1];
        CALL_THIS(((uint32_t *)*o)[0x38 / 4], o, pB, pC);
    }
    {
        int32_t x2 = (int32_t)((uint32_t)FIELD(int32_t, FIELD(uint8_t *, self, 0x64), 4) << 1);
        FIELD(uint32_t, self, 0x2c) = *pB - (uint32_t)(x2 / 1000);
    }
    {
        uint32_t mask = (FIELD(uint32_t, self, 0x44) != 0) ? 0x28u : 0u;
        uint32_t v = mask + a2;
        FIELD(uint32_t, self, 0x30) = (v & 1) + v;
    }
}
