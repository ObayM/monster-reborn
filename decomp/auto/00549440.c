#include "../decomp.h"

/* the count at this+8 is zero */
GAME_FN(0x549440, THISCALL, uint32_t, HookList_IsEmpty, (uint32_t *self)) {
    return (int32_t)self[2] == 0;
}
