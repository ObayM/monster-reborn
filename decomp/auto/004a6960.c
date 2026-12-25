#include "../decomp.h"

/* top bit of byte i in the current 256-byte page */
GAME_FN(0x4a6960, THISCALL, uint32_t, DirectKeyboard_IsDown, (uint8_t *self, uint32_t i))
{
    return self[(FIELD(uint32_t, self, 4) << 8) + i + 8] >> 7;
}
