#include "../decomp.h"

typedef struct MixState MixState;
struct MixState {
    uint32_t src_level; /* 0x00 */
    uint32_t dst_level; /* 0x04 */
};
_Static_assert(offsetof(MixState, src_level) == 0 && offsetof(MixState, dst_level) == 4, "MixState");

/* mixes the first three bytes of in into out through two level bytes taken from self and in[3] */
GAME_FN(0x4ed3b0, THISCALL, void, Pixel24_MixTwoAlphas, (MixState *self, uint8_t *out, const uint8_t *in)) {
    uint32_t src_level = (uint32_t)Pixel_MulTable[(in[3] << 8) + self->src_level] << 8;
    uint32_t dst_level = (uint32_t)Pixel_AlphaTable[self->dst_level] << 8;

    uint8_t out0 = out[0];
    uint8_t out1 = out[1];
    uint8_t out2 = out[2];
    uint8_t in0 = in[0];
    uint8_t in1 = in[1];
    uint8_t in2 = in[2];

    uint8_t r0 = Pixel_MulTable[out0 + dst_level] + Pixel_MulTable[in0 + src_level];
    uint8_t r1 = Pixel_MulTable[in1 + src_level] + Pixel_MulTable[out1 + dst_level];
    uint8_t r2 = Pixel_MulTable[in2 + src_level] + Pixel_MulTable[out2 + dst_level];

    out[1] = r1;
    out[2] = r2;
    out[0] = r0;
}
