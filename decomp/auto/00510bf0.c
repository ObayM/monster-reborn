#include "../decomp.h"

GAME_FN(0x510bf0, THISCALL, void, Pixel32_SubSat, (uint32_t *self, uint32_t *other)) {
    uint32_t a = *self;
    uint32_t b = *other;
    uint32_t n = ~a;
    uint32_t t = (n ^ b) & 0xfefefe;
    t += (n & b) * 2;
    t >>= 8;
    t &= 0x10101;
    t += 0x7f7f7f;
    t ^= 0x7f7f7f;
    *self = (t | a) - (t | b);
}
