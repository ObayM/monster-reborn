#include "../decomp.h"

typedef struct MixState MixState;
struct MixState {
    uint32_t idx0; /* 0x00 */
    uint32_t idx1; /* 0x04 */
};
_Static_assert(offsetof(MixState, idx0) == 0 && offsetof(MixState, idx1) == 4, "MixState");

/* mixes the first three bytes of a using two lookup tables driven by self and b[3] */
GAME_FN(0x4ed3b0, THISCALL, void, Pixel24_MixTwoAlphas, (MixState *self, uint8_t *a, uint8_t *b)) {
    uint32_t f0 = self->idx0;
    uint32_t f1 = self->idx1;

    uint32_t s = (uint32_t)*(uint8_t *)(ADDR(Pixel_MulTable) + ((uint32_t)b[3] << 8) + f0) << 8;
    uint32_t e = (uint32_t)*(uint8_t *)(ADDR(Pixel_AlphaTable) + f1) << 8;

    uint8_t a0 = a[0], a1 = a[1], a2 = a[2];
    uint8_t b0 = b[0], b1 = b[1], b2 = b[2];

    uint8_t r0 = (uint8_t)(*(uint8_t *)(ADDR(Pixel_MulTable) + (uint32_t)a0 + e) +
                           *(uint8_t *)(ADDR(Pixel_MulTable) + (uint32_t)b0 + s));
    uint8_t r1 = (uint8_t)(*(uint8_t *)(ADDR(Pixel_MulTable) + (uint32_t)b1 + s) +
                           *(uint8_t *)(ADDR(Pixel_MulTable) + (uint32_t)a1 + e));
    uint8_t r2 = (uint8_t)(*(uint8_t *)(ADDR(Pixel_MulTable) + (uint32_t)b2 + s) +
                           *(uint8_t *)(ADDR(Pixel_MulTable) + (uint32_t)a2 + e));

    a[1] = r1;
    a[2] = r2;
    a[0] = r0;
}
