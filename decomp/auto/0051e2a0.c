#include "../decomp.h"

/* Blends a 16-bit value through lookup tables, skipping when the key matches self+4. */
GAME_FN(0x51e2a0, THISCALL, uint32_t, Tinted555_AddKeyed, (uint8_t *self, uint16_t *param_2, uint32_t *param_3)) {
    uint16_t cmpVal = *(const uint16_t *)param_3;
    if (cmpVal == *(const uint16_t *)(self + 4)) {
        return (uint32_t)(uintptr_t)param_3;
    }

    uint32_t uVar3 = *param_3;
    uint32_t base = (uint32_t)(*self) << 8;
    const uint8_t *tbl8 = (const uint8_t *)ADDR(Pixel_MulTable);

    uint32_t b1 = tbl8[base + ((uVar3 >> 7) & 0xf8u)] & 0xf8u;
    uint32_t b2 = tbl8[base + ((uVar3 >> 2) & 0xf8u)] & 0xf8u;
    uint32_t b3 = tbl8[base + (((uVar3 & 0xffu) << 3) & 0xffu)];

    uint32_t low = (((b1 << 5) | b2) << 2) | (b3 >> 3);
    low &= 0xffffu;

    uint32_t high = (uVar3 >> 16) & 0xfu;
    uint32_t index = (high << 16) + low;

    const uint16_t *tbl16 = (const uint16_t *)0x82ee04;
    uint32_t uVar2 = (uint32_t)tbl16[index];
    uint32_t uVar1 = (uint32_t)*param_2;

    uint32_t uVar4 =
        (((((((uVar2 ^ uVar1) & 0x7bdeu) + ((uVar2 & uVar1) << 1)) >> 5) & 0x421u)
          + 0x3defu) ^ 0x3defu);
    uint32_t res = ((uVar2 - uVar4) + uVar1) | uVar4;
    *param_2 = (uint16_t)res;
    return res;
}
