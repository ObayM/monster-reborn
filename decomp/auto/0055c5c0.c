#include "../decomp.h"

/* Asks to replace the current screen. */
GAME_FN(0x55c5c0, THISCALL, uint32_t, SceneStack_GoTo, (void *self, uint32_t value)) {
    FIELD(uint32_t, self, 0x14) = 1;
    FIELD(uint32_t, self, 0x18) = value;
    return value;
}
