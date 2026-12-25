#include "../decomp.h"

GAME_FN(0x43e5e0, THISCALL, void, DialogButton_Press, (uint8_t *self)) {
    FIELD(uint8_t, self, 0x26) = 1;
    FIELD(uint32_t, self, 0x2c) = 0x100;
}
