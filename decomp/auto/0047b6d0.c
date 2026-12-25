#include "../decomp.h"

GAME_FN(0x47b6d0, THISCALL, uint32_t, TextBox_GetSurface, (uint32_t self)) {
    return self + 0x3cc;
}
