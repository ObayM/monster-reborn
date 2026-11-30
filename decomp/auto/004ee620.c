#include "../decomp.h"

/* blend two RGB565 pixels 50/50 in place: *dst = avg(*dst, *src) */
GAME_FN(0x4ee620, THISCALL, void, Pixel565_Blend_4ee620, (uint16_t *dst, uint16_t *src)) {
    uint32_t a = *src;
    uint32_t b = *dst;
    uint32_t t = ((((a ^ b) >> 1) & 0x7bef) + (a & b)) & 0x8410;
    int16_t s = (int16_t)(t + 0x3df0);
    uint32_t d = ((((uint32_t)(int32_t)(s >> 5)) & 0xfbff) + 0x200) ^ 0x3ef;
    *dst = (uint16_t)(((a - d) + b) | d);
}
