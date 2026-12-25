#include "../decomp.h"

/* Asks to open a screen and recreate this one on return. */
GAME_FN(0x55c5e0, THISCALL, uint32_t, SceneStack_CallUnloading, (uint32_t *self, uint32_t value)) {
    FIELD(uint32_t, self, 0x14) = 2;
    FIELD(uint32_t, self, 0x18) = value;
    return value;
}
