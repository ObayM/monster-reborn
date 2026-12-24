#include "../decomp.h"

/* validates two encoded slots, transforms their 16-bit state, and forwards both to the device */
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

    uint32_t w1_first = GAME_VAR(uint32_t, 0xa55070) & 0xffffU;
    uint32_t r1 = CALL_CDECL(0x41cee0, w1_first & 1U, (w1_first >> 1) & 0x1fU, (w1_first >> 6) & 0xffU);
    if (r1 == 0)
        return 0;

    uint32_t w2 = (uint32_t)GAME_VAR(uint16_t, 0xa55072);
    uint32_t r2 = CALL_CDECL(0x41cee0, w2 & 1U, (w2 >> 1) & 0x1fU, (w2 >> 6) & 0xffU);
    if (r2 == 0)
        return 0;

    uint8_t *frame = (uint8_t *)guest_frame();
    volatile uint16_t *pA = (volatile uint16_t *)(frame + 8);
    volatile uint16_t *pB = (volatile uint16_t *)(frame + 6);

    uint16_t uninit = ORIG_STACK(uint16_t, 8);
    uint16_t w2w = (uint16_t)w2;

    uint16_t ax = (uint16_t)(((((uint32_t)(uint16_t)(w2w ^ uninit)) & 0x7fffU) ^ (uint32_t)w2w) & 0xffffU);
    *pA = ax;

    uint32_t bit = ((uint32_t)(uint8_t)w2w ^ (uint32_t)(uint8_t)ax) & 1U;
    ax ^= (uint16_t)bit;

    uint16_t di = (uint16_t)(((uint32_t)w2w ^ (uint32_t)ax) & 0x4000U);
    ax ^= di;

    uint16_t cxmask = (uint16_t)(((uint32_t)w2w ^ (uint32_t)ax) & 0x3fc0U);
    ax ^= cxmask;

    *pA = ax;
    uint16_t x1 = ax;

    uint32_t ecx = GAME_VAR(uint32_t, 0xa55070);
    uint16_t w1 = (uint16_t)(ecx & 0xffffU);

    uint16_t out2 = (uint16_t)((((uint32_t)(uint8_t)w2w ^ (uint32_t)(uint8_t)x1) & 0x3eU) ^ (uint32_t)x1);
    *pB = out2;

    uint32_t eax = ecx ^ (uint32_t)x1;
    eax = (eax & 0x7fffU) ^ ecx;
    uint16_t ax2 = (uint16_t)eax;
    *pA = ax2;

    uint32_t bit2 = ((uint32_t)(uint8_t)w1 ^ (uint32_t)(uint8_t)ax2) & 1U;
    ax2 ^= (uint16_t)bit2;
    *pA = ax2;

    uint16_t di2 = (uint16_t)(((uint32_t)w1 ^ (uint32_t)ax2) & 0x4000U);
    ax2 ^= di2;
    *pA = ax2;

    uint16_t cx2 = (uint16_t)(((uint32_t)w1 ^ (uint32_t)ax2) & 0x3fc0U);
    ax2 ^= cx2;
    *pA = ax2;

    uint16_t out1 = (uint16_t)((((uint32_t)(uint8_t)w1 ^ (uint32_t)(uint8_t)ax2) & 0x3eU) ^ (uint32_t)ax2);
    *pA = out1;

    return CALL_THIS(0x41db40, self, (void *)(frame + 8), (void *)(frame + 6));
}
