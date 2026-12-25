#include "../decomp.h"

/* moves a position on by 4 */
GAME_FN(0x454000, THISCALL, void, ExodiaEffect_Update, (uint8_t *self)) {
    FIELD(uint32_t, self, 0x10) += 4;
}
