#include "../decomp.h"

/* converts a 16-bit packed color into another 15-bit packed layout in *dst */
GAME_FN(0x4c7600, THISCALL, void, Color_Convert_4c7600, (uint16_t *dst, uint16_t *src)) {
    uint32_t w = *src;
    uint32_t hi = w >> 8;
    uint32_t mid, low;

    hi &= 0xf8;
    mid = (w >> 3) & 0xf8;
    low = w & 0x1f;

    uint32_t v = ((hi << 5) | mid);
    v = (v << 2) | low;
    *dst = (uint16_t)v;
}
