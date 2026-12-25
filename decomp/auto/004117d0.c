#include "../decomp.h"

GAME_FN(0x4117d0, THISCALL, uint32_t, Game_GetDeckStore, (uint32_t self)) {
    return self + 0xf68;
}
