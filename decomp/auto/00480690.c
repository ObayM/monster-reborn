#include "../decomp.h"

/* centres a position using the extents from 0x480230 and 0x4801e0, then forwards to 0x4803c0 */
GAME_FN(0x480690, THISCALL, uint32_t, sub_480690, (void *self, uint32_t a1, int32_t x, int32_t y, uint32_t a4, uint32_t a5, uint32_t a6)) {
    int32_t w = (int32_t)CALL_THIS(0x480230, self, a4, a5, a6);
    int32_t nx = x + w / 2;
    int32_t h = (int32_t)CALL_THIS(0x4801e0, self);
    int32_t ny = y - h / 2;
    return CALL_FAST(0x4803c0, self, (uint32_t)nx, a1, (uint32_t)nx, (uint32_t)ny, a4, a5, a6);
}
