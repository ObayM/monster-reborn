#include "../decomp.h"

/* returns the 32-bit value at +0x54 when the flag at +0x3c is set, else 0 */
GAME_FN(0x41c380, THISCALL, uint32_t, ScrollBar_GetValue, (void *self)) {
    if (FIELD(uint8_t, self, 0x3c) != 0) {
        return FIELD(uint32_t, self, 0x54);
    }
    return 0;
}
