#include "../decomp.h"

/* Blends a 16-bit color entry using a lookup table unless its key matches self */
GAME_FN(0x51d990, THISCALL, void, BlendColor_51d990, (uint16_t *self, uint16_t *dst, const uint16_t *key)) {
    if (key[0] != self[0]) {
        uint32_t idx = (uint32_t)key[0] +
                       (((uint32_t)((const uint8_t *)key)[2] & 0xfu) << 16);
        uint32_t dst0 = (uint32_t)dst[0];
        uint32_t uVar2 = ((const uint16_t *)0x82ee04)[idx];
        uint32_t ecx = (uVar2 ^ dst0) & 0x7bdeu;
        uint32_t edi = uVar2 & dst0;

        ecx = (ecx + edi * 2u) >> 5;
        ecx &= 0x421u;
        ecx = (ecx + 0x3defu) ^ 0x3defu;

        uint32_t result = (uVar2 - ecx) + dst0;
        result |= ecx;
        dst[0] = (uint16_t)result;
    }
}
