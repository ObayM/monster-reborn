#include "../decomp.h"

static uint16_t sub_40d900_Transform(uint16_t ref, uint16_t in) {
    uint16_t x = (uint16_t)(((((uint32_t)ref ^ (uint32_t)in) & 0x7fffU) ^ (uint32_t)ref));
    x = (uint16_t)((uint32_t)x ^ (((uint32_t)ref ^ (uint32_t)x) & 1U));
    x = (uint16_t)((uint32_t)x ^ (((uint32_t)ref ^ (uint32_t)x) & 0x4000U));
    x = (uint16_t)((uint32_t)x ^ (((uint32_t)ref ^ (uint32_t)x) & 0x3fc0U));
    return x;
}

/* validates two encoded slots, transforms their 16-bit state, and forwards the results to the active device */
GAME_FN(0x40d900, CDECLCALL, uint32_t, sub_40d900, (void)) {
    uint32_t flags = GAME_VAR(uint32_t, 0xa5506a);
    void *self = (void *)GAME_VAR(uint32_t, 0x5f300c);

    if ((flags & 0xff00U) != 0) {
        uint32_t r = CALL_THIS(0x41d0c0, self);
        if ((uint8_t)r == 0)
            GAME_VAR(uint16_t, 0xa5506a) &= 0xfffeU;
        return r;
    }

    GAME_VAR(uint16_t, 0xa5506a) = (uint16_t)((flags & 0xffU) ^ 0x100U);

    uint32_t w1_arg = GAME_VAR(uint32_t, 0xa55070) & 0xffffU;
    uint32_t r1 = CALL_CDECL(0x41cee0, w1_arg & 1U, (w1_arg >> 1) & 0x1fU, (w1_arg >> 6) & 0xffU);
    if (r1 == 0)
        return 0;

    uint32_t w2_arg = (uint32_t)GAME_VAR(uint16_t, 0xa55072);
    uint32_t r2 = CALL_CDECL(0x41cee0, w2_arg & 1U, (w2_arg >> 1) & 0x1fU, (w2_arg >> 6) & 0xffU);
    if (r2 == 0)
        return 0;

    uint16_t localbuf[3];
    uint16_t ref2 = GAME_VAR(uint16_t, 0xa55072);
    uint16_t x1 = sub_40d900_Transform(ref2, ORIG_STACK(uint16_t, 8));

    uint32_t w = GAME_VAR(uint32_t, 0xa55070);
    uint16_t ref1 = (uint16_t)w;

    localbuf[0] = (uint16_t)(((ref2 ^ x1) & 0x3eU) ^ x1);
    uint16_t x2 = sub_40d900_Transform(ref1, x1);
    localbuf[1] = (uint16_t)(((ref1 ^ x2) & 0x3eU) ^ x2);
    localbuf[2] = ORIG_STACK(uint16_t, 10);

    return CALL_THIS(0x41db40, self, &localbuf[1], &localbuf[0]);
}
