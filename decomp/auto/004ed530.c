#include "../decomp.h"

/* blends three color bytes through lookup tables using this state and a reference color */
GAME_FN(0x4ed530, THISCALL, uint32_t, Keyed24_MixTwoAlphas, (uint32_t *self, uint8_t *param_2, uint32_t *param_3)) {
    uint32_t diff = *param_3 ^ self[0];

    if ((diff & 0x00ffffffu) != 0) {
        const uint8_t *t1 = (const uint8_t *)ADDR(Pixel_MulTable);
        const uint8_t *t2 = (const uint8_t *)ADDR(Pixel_AlphaTable);
        uint8_t *p2 = param_2;
        uint8_t *p3 = (uint8_t *)param_3;

        uint32_t i6 = (uint32_t)t1[(uint32_t)p3[3] * 0x100u + self[1]] * 0x100u;
        uint32_t i5 = (uint32_t)t2[self[2]] * 0x100u;

        uint8_t r1 = (uint8_t)(t1[p3[1] + i6] + t1[p2[1] + i5]);
        uint8_t r0 = (uint8_t)(t1[p2[0] + i5] + t1[p3[0] + i6]);
        uint8_t r2 = (uint8_t)(t1[p3[2] + i6] + t1[p2[2] + i5]);

        p2[1] = r1;
        p2[2] = r2;
        p2[0] = r0;
        return (uint32_t)param_2;
    }

    return diff;
}
