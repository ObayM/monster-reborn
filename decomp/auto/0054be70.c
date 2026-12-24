#include "../decomp.h"

/* returns a pointer to a sub-object 0x12e bytes into this */
GAME_FN(0x54be70, THISCALL, uint32_t, sub_54be70, (uint32_t self)) {
    return self + 0x12e;
}
