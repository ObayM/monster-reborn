#include "../decomp.h"

/* Animates a card coming to the top, then shows it. */
GAME_FN(0x43c730, THISCALL, uint32_t, Pile_StartNewTop, (void *self, uint32_t param)) {
    FIELD(uint32_t, self, 0x18) = 7;
    FIELD(uint32_t, self, 0x1c) = 0;
    FIELD(uint32_t, self, 0xbc) = param;
    return param;
}
