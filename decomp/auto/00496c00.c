#include "../decomp.h"

GAME_FN(0x496c00, THISCALL, uint32_t, Canvas_GetBounds, (uint32_t self)) {
    return self + 0xc;
}
