#include "../decomp.h"

/* applies a per-palette delta lookup to three color bytes in place */
GAME_FN(0x4ed710, THISCALL, void, Pixel24_MixOwnAlpha, (uint8_t *dst_param, const uint8_t *src_param, int32_t index)) {
    volatile uint8_t *dst = dst_param;
    const volatile uint8_t *src = src_param;
    uint32_t table;
    uint32_t off;
    uint8_t cur2, cur1, cur0;
    uint8_t delta;

    table = *(const volatile uint8_t *)(uint32_t)(ADDR(Pixel_MulTable) + (uint32_t)index + ((uint32_t)src[3] << 8));
    off = table << 9;

    cur2 = dst[2];
    delta = *(const volatile uint8_t *)(uint32_t)(ADDR(Pixel_DiffTable) + off + ((uint32_t)src[2] - (uint32_t)cur2));
    cur1 = dst[1];
    dst[2] = (uint8_t)(cur2 + delta);

    delta = *(const volatile uint8_t *)(uint32_t)(ADDR(Pixel_DiffTable) + off + ((uint32_t)src[1] - (uint32_t)cur1));
    cur0 = dst[0];
    dst[1] = (uint8_t)(cur1 + delta);

    delta = *(const volatile uint8_t *)(uint32_t)(ADDR(Pixel_DiffTable) + off + ((uint32_t)src[0] - (uint32_t)cur0));
    dst[0] = (uint8_t)(cur0 + delta);
}
