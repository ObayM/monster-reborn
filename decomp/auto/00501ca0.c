#include "../decomp.h"

/* mixes a 32-bit value from *other into *self using a bitwise blend */
GAME_FN(0x501ca0, THISCALL, uint32_t, PixelPair555_AddSat, (uint32_t *self, uint32_t *other)) {
    uint32_t uVar1 = *other;
    uint32_t uVar2 = *self;
    uint32_t t = ((((uVar1 ^ uVar2) & 0x7bde7bdeu) + (uVar1 & uVar2) * 2u) >> 5) & 0x04210421u;
    t = (t + 0x3def3defu) ^ 0x3def3defu;
    *self = (uVar1 - t + uVar2) | t;
    return (uint32_t)self;
}
