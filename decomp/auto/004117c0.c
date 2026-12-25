#include "../decomp.h"

GAME_FN(0x4117c0, THISCALL, uint32_t, Game_GetRegistry, (uint32_t self)) {
    return self + 0xf38;
}
