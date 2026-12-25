#include "../decomp.h"

/* moves a position on by 4 */
GAME_FN(0x4524e0, THISCALL, void, FusionEffect_Update, (uint8_t *self))
{
    FIELD(uint32_t, self, 0x14) += 4;
}
