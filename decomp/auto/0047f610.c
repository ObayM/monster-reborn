#include "../decomp.h"

/* sets current/previous values at 0x424/0x428 and a flag-dependent value (0x100 or -0x100) at 0x440 */
GAME_FN(0x47f610, THISCALL, void, sub_47f610_47f610, (uint8_t *self, uint32_t value, uint32_t flag)) {
    uint32_t old = FIELD(uint32_t, self, 0x424);
    FIELD(uint32_t, self, 0x428) = old;
    FIELD(uint32_t, self, 0x424) = value;
    FIELD(uint32_t, self, 0x440) = ((uint8_t)flag != 0 ? 0x200u : 0u) - 0x100u;
}
