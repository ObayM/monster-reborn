#include "../decomp.h"

/* Erase a range from a contiguous container of 20-byte elements, shifting the tail left. */
GAME_FN(0x548ed0, THISCALL, uint32_t, Vector_EraseRange_548ed0,
        (uint8_t *self, uint32_t first, uint32_t last)) {
    uint32_t end = *(uint32_t *)(self + 8);
    uint32_t dst = first;
    uint32_t src = last;

    while (src != end) {
        volatile uint32_t *d = (volatile uint32_t *)dst;
        const volatile uint32_t *s = (const volatile uint32_t *)src;

        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        d[3] = s[3];
        d[4] = s[4];

        src += 0x14;
        dst += 0x14;
    }

    *(uint32_t *)(self + 8) = dst;
    ORIG_STACK(volatile uint32_t, 0x10) = end;
    return first;
}
