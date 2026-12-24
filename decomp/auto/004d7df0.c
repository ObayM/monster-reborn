#include "../decomp.h"

/* adds a table-based per-channel colour delta (bytes 0..2) from src to self and clears byte 3 */
GAME_FN(0x4d7df0, THISCALL, uint32_t, Color_AddDelta_4d7df0, (uint8_t *self, const uint8_t *src, int32_t param)) {
    const uint8_t *tbl = (const uint8_t *)0x60ef03;
    uint32_t off = (uint32_t)param << 9;
    uint32_t idx;
    uint8_t c, v;

    c = self[0];
    v = src[0];
    idx = (uint32_t)v - (uint32_t)c;
    v = tbl[idx + off];
    self[0] = (uint8_t)(v + c);

    c = self[1];
    v = src[1];
    idx = (uint32_t)v - (uint32_t)c;
    v = tbl[idx + off];
    self[1] = (uint8_t)(v + c);

    c = self[2];
    v = src[2];
    idx = (uint32_t)v - (uint32_t)c;
    v = tbl[idx + off];
    self[3] = 0;
    self[2] = (uint8_t)(v + c);

    return (uint32_t)(uintptr_t)self;
}
