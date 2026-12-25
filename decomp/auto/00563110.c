#include "../decomp.h"

/* Starts at the beginning of this string. */
GAME_FN(0x563110, THISCALL, void, TextStyle_SetText, (uint32_t *self, uint32_t value)) {
    self[0x68 / 4] = value; /* 0x68 */
    self[0x6c / 4] = value; /* 0x6c */
}
