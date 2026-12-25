#include "../pixels.h"

/* Blends the RGB565 pixel at dst towards the source, per channel, through the two color lookup tables */
GAME_FN(0x4ed930, THISCALL, uint32_t, Pixel565_MixPerChannel, (uint16_t *dst, const uint8_t *src, uint32_t alpha)) {
    uint16_t dest = *dst;
    uint32_t source = src[0] | src[1] << 8;
    uint32_t level = TAB8(MUL_TABLE, alpha + (src[2] << 12));
    uint32_t r = (TAB8(INV_TABLE, level + ((dest >> 8) & 0xf8)) + TAB8(MUL_TABLE, level + (src[1] & 0xf8))) & 0xf8;
    uint32_t g = (TAB8(INV_TABLE, level + ((dest >> 3) & 0xfc)) + TAB8(MUL_TABLE, level + ((source >> 3) & 0xfc))) & 0xfc;
    uint32_t b = (TAB8(MUL_TABLE, level + ((src[0] << 3) & 0xff)) + TAB8(INV_TABLE, level + (((dest & 0xff) << 3) & 0xff))) & 0xff;

    *dst = (uint16_t)((r << 8) | (g << 3) | (b >> 3));
    return (uint32_t)(uintptr_t)dst;
}
