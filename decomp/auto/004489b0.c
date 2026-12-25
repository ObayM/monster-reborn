#include "../decomp.h"

/* byte getter at offset 0x18 */
GAME_FN(0x4489b0, THISCALL, uint8_t, Match_IsScreenActive, (uint8_t *self)) {
    return FIELD(uint8_t, self, 0x18);
}
