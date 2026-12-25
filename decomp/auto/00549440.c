#include "../decomp.h"

/* returns 1 if the field at offset 8 is zero */
GAME_FN(0x549440, THISCALL, uint32_t, HookList_IsEmpty, (int this_)) {
    return *(int *)(this_ + 8) == 0;
}
