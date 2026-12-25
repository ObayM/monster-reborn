#include "../types/std.h"

/* Erase a range from a contiguous container of 20-byte elements, shifting the tail left. */
GAME_FN(0x548ed0, THISCALL, uint32_t, DeviceVector_Erase,
        (uint8_t *self, uint32_t first, uint32_t last)) {
    Vector *vector = (Vector *)self;
    uint32_t end = (uint32_t)vector->last;
    uint32_t dst = first;
    uint32_t src = last;

    for (; src != end; src += 0x14, dst += 0x14) {
        volatile uint32_t *d = (volatile uint32_t *)dst;
        const volatile uint32_t *s = (const volatile uint32_t *)src;

        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        d[3] = s[3];
        d[4] = s[4];
    }

    vector->last = (uint8_t *)dst;
    ORIG_STACK(volatile uint32_t, 0x10) = end;
    return first;
}
