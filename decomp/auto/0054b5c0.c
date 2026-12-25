#include "../decomp.h"

/* Stores whether the software cursor is in use and tells the drawer to hide it when not. */
GAME_FN(0x54b5c0, THISCALL, void, SoftCursor_SetActive, (void *self, uint32_t active)) {
    if (FIELD(uint8_t, self, 0x10) != (uint8_t)active) {
        FIELD(uint8_t, self, 0x10) = (uint8_t)active;
        CALL(SoftCursor_SetHidden, self, (uint8_t)active == 0);
    }
}
