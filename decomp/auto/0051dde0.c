#include "../decomp.h"

/* Updates a 16-bit value using a banked table lookup unless the key matches self. */
GAME_FN(0x51dde0, THISCALL, void, Keyed555_SubFaded, (uint16_t *self, uint16_t *dst, uint16_t *src)) {
    uint16_t key = *src;

    if (key == *self) {
        return;
    }

    uint32_t bank = ((uint32_t)(*(uint8_t *)((uint8_t *)src + 2)) & 0xFu) << 16;
    uint32_t d = *dst;
    uint32_t index = bank + (uint32_t)key;
    uint16_t tableVal = ((const uint16_t *)0x82ee04u)[index];

    uint32_t inv = ~d;
    uint32_t a = (inv ^ (uint32_t)tableVal) & 0x7bdeu;
    uint32_t b = (inv & (uint32_t)tableVal) << 1;
    uint32_t temp = (a + b) >> 5;

    temp &= 0x421u;
    temp = (temp + 0x3defu) ^ 0x3defu;

    *dst = (uint16_t)((temp | d) - (temp | (uint32_t)tableVal));
}
