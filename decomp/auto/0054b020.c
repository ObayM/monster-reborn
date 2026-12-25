#include "../decomp.h"

/* clears two flag bytes at offsets 0x06 and 0x07 of the object */
GAME_FN(0x54b020, THISCALL, void, Mouse_ForgetPresses, (uint8_t *self)) {
    FIELD(uint8_t, self, 0x6) = 0;
    FIELD(uint8_t, self, 0x7) = 0;
}
