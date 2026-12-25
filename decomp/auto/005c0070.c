#include "../decomp.h"

/* returns this unchanged */
GAME_FN(0x5c0070, THISCALL, uint32_t, GameObj_GetSelf, (uint32_t self)) {
    return self;
}
