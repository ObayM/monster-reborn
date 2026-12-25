#include "../decomp.h"

/* averages two 565 pixels 50/50 in place, saturating each channel */
GAME_FN(0x4ee620, THISCALL, void, Pixel565_AddSat, (uint16_t *dst, uint16_t *src)) {
    uint32_t a = *src;
    uint32_t b = *dst;
    uint32_t carry = ((((a ^ b) >> 1) & 0x7bef) + (a & b)) & 0x8410;
    int16_t sum = (int16_t)(carry + 0x3df0);
    uint32_t mask = ((((uint32_t)(int32_t)(sum >> 5)) & 0xfbff) + 0x200) ^ 0x3ef;
    *dst = (uint16_t)(((a - mask) + b) | mask);
}
