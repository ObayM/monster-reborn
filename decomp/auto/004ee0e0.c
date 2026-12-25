#include "../decomp.h"

/* Adds signed delta bytes from a 512-entry table at 0x60ef03 to bytes 0-2 of an RGBA-like 4-byte value. */
GAME_FN(0x4ee0e0, THISCALL, uint32_t, Pixel32_MixSourceAlpha, (uint8_t *param_1, uint8_t *param_2)) {
    volatile uint8_t *p1 = param_1;
    const volatile uint8_t *p2 = param_2;

    uint32_t d = p2[2];
    uint32_t hi = p2[3];
    uint8_t cl2 = p1[2];
    uint32_t esi = hi << 9;
    uint32_t idx = d - (uint32_t)cl2;
    uint8_t v2 = *(volatile uint8_t *)(0x60ef03u + esi + idx);
    uint8_t sum2 = (uint8_t)(v2 + cl2);

    uint8_t cl1 = p1[1];
    p1[2] = sum2;

    d = p2[1];
    idx = d - (uint32_t)cl1;
    uint8_t v1 = *(volatile uint8_t *)(0x60ef03u + esi + idx);
    uint8_t sum1 = (uint8_t)(v1 + cl1);

    uint8_t cl0 = p1[0];
    p1[1] = sum1;

    d = p2[0];
    idx = d - (uint32_t)cl0;
    uint8_t v0 = *(volatile uint8_t *)(0x60ef03u + esi + idx);
    uint8_t sum0 = (uint8_t)(v0 + cl0);

    p1[3] = 0;
    p1[0] = sum0;

    return (uint32_t)(uintptr_t)param_1;
}
