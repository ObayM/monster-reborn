#include "../decomp.h"

/* population count (number of set bits) of a 32-bit value */
GAME_FN(0x43b9d0, CDECLCALL, uint32_t, PopCount_43b9d0, (uint32_t x)) {
    uint32_t u;
    u = (x >> 1 & 0x55555555u) + (x & 0x55555555u);
    u = (u >> 2 & 0x33333333u) + (u & 0x33333333u);
    u = (u >> 4 & 0x0f0f0f0fu) + (u & 0x0f0f0f0fu);
    u = (u >> 8 & 0x00ff00ffu) + (u & 0x00ff00ffu);
    return (u >> 16) + (u & 0xffffu);
}
