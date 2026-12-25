#include "../decomp.h"

GAME_FN(0x497810, THISCALL, uint32_t, Canvas_GetPixels, (void *self)) {
    return FIELD(uint32_t, self, 0x08);
}
