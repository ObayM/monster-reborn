#include "../decomp.h"

/* clears a byte flag at offset 0x30 of the object */
GAME_FN(0x47c540, THISCALL, void, LifeDisplay_ClearHold, (uint8_t *self)) {
    self[0x30] = 0;
}
