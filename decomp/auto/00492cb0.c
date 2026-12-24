#include "../decomp.h"

GAME_FN(0x492cb0, THISCALL, uint32_t, sub_492cb0, (void *self)) {
    uint32_t adjusted = (uint32_t)self - *(uint32_t *)((uint8_t *)self - 4);
    return *(uint32_t *)(adjusted - 0x40);
}
