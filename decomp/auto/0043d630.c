#include "../decomp.h"

/* counts down, by 8 in mode 1 and by 1 in mode 9, then stops */
GAME_FN(0x43d630, THISCALL, void, BanishedPile_Update, (uint8_t *self))
{
    int32_t mode = FIELD(int32_t, self, 0x18);
    int32_t *counter = &FIELD(int32_t, self, 0x1c);

    if (mode == 1 && (*counter -= 8))
        return;
    if (mode == 9 && --*counter > 0)
        return;
    FIELD(uint32_t, self, 0x18) = 0;
    *counter = 0;
}
