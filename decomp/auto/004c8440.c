#include "../pixels.h"

/* blends a 16-bit pixel at dst with src, the opacity coming from the alpha byte beside the source pixel */
GAME_FN(0x4c8440, THISCALL, uint32_t, Pixel565_MixOwnAlpha, (uint16_t *dst, uint16_t *src, int32_t level)) {
    uint8_t own = *((uint8_t *)src + 2);
    uint32_t idx = ((uint32_t)own + ((uint32_t)level << 4)) << 4;
    uint32_t alpha = ((uint32_t)TAB8(MUL_TABLE, idx) & 0xf0) << 12;
    uint32_t dst_lookup = (alpha ^ 0xf0000) + (uint32_t)*dst;
    uint32_t src_lookup = (uint32_t)*src + alpha;
    uint16_t mixed = (uint16_t)(GAME_VAR(uint16_t, TABLE_565 + dst_lookup * 2) + GAME_VAR(uint16_t, TABLE_565 + src_lookup * 2));
    *dst = mixed;
    return (uint32_t)dst;
}
