#include "../decomp.h"

/* byte getter at offset 0x14 */
GAME_FN(0x453e10, THISCALL, uint8_t, Effect_IsBusyAt14, (uint8_t *self)) {
    return FIELD(uint8_t, self, 0x14);
}
