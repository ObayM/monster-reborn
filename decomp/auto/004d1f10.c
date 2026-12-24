#include "../decomp.h"

/* updates a 3-byte state in place using a table lookup keyed by src[i] - 2*state[i] */
GAME_FN(0x4d1f10, THISCALL, uint8_t *, State_Update3_4d1f10, (uint8_t *self, uint8_t *src, uint32_t unused)) {
    uint32_t a0 = self[0];
    uint32_t b0 = src[0];
    uint8_t t0 = *(uint8_t *)(uintptr_t)(0x0060ef03u + (b0 - a0 * 2));
    uint32_t a1 = self[1];
    self[0] = (uint8_t)(t0 + a0);
    uint32_t b1 = src[1];
    uint8_t t1 = *(uint8_t *)(uintptr_t)(0x0060ef03u + (b1 - a1 * 2));
    uint32_t a2 = self[2];
    self[1] = (uint8_t)(t1 + a1);
    uint32_t b2 = src[2];
    uint8_t t2 = *(uint8_t *)(uintptr_t)(0x0060ef03u + (b2 - a2 * 2));
    self[2] = (uint8_t)(t2 + a2);
    (void)unused;
    return self;
}
