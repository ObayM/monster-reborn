#include "../decomp.h"

static uint32_t Sar16_4884c0(uint32_t x) {
    if (x & 0x80000000u) {
        return (x >> 16) | 0xffff0000u;
    }
    return x >> 16;
}

/* computes two parameters and forwards them to a virtual method */
GAME_FN(0x4884c0, THISCALL, uint32_t, Dialog_DrawSliding, (void *self, uint32_t param_2)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    int32_t x = *(int32_t *)((uint8_t *)self + 0x14);
    uint32_t val;

    *(uint32_t *)(frame + 0x0) = 0;

    if (x <= 0) {
        int32_t t = (int32_t)((uint32_t)x + 0x100u);
        int32_t half = t / 2;
        uint32_t idx = ((uint32_t)half - 0x80u) & 0x1ffu;
        uint32_t tbl = GAME_VAR(uint32_t, ADDR(Math_Cosines) + idx * 4u);
        val = Sar16_4884c0(tbl * 600u) - 0x258u;
    } else {
        uint32_t e = 0x100u - (uint32_t)x;
        if ((int32_t)e < 0x80) {
            uint32_t p = e * 3u - 0x180u;
            p *= 5u;
            p *= 5u;
            p <<= 3;
            val = (uint32_t)((int32_t)p / 128);
        } else {
            uint32_t idx = (e * 2u + 0x80u) & 0x1ffu;
            uint32_t tbl = GAME_VAR(uint32_t, ADDR(Math_Cosines) + idx * 4u);
            uint32_t s = (0u - tbl) << 5;
            val = Sar16_4884c0(s);
        }
    }

    *(uint32_t *)(frame + 0x4) = val;

    uint32_t *vtbl = *(uint32_t **)((uint8_t *)self + 0x0);
    return CALL_THIS(vtbl[0x30 / 4], self, param_2,
                     *(uint32_t *)((uint8_t *)self + 0x1c),
                     *(uint32_t *)((uint8_t *)self + 0x20),
                     (void *)(frame + 0x0));
}
