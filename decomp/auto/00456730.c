#include "../decomp.h"

/* moves a position on by 8 */
GAME_FN(0x456730, THISCALL, void, Advance_456730, (uint8_t *self))
{
    FIELD(uint32_t, self, 0x10) += 8;
}
