#include "../decomp.h"

/* checks availability and selectable state via two helper lookups */
GAME_FN(0x582040, CDECLCALL, uint32_t, sub_582040, (uint8_t *self)) {
    uint32_t flag = self[2] & 1;

    if (CALL(Effect_CountTargetsOf, self, 1u - flag) == 0) {
        return 0;
    }

    flag = self[2] & 1;
    return CALL(Effect_CountTargetsOf, self, flag) != 0 ? 2u : 0u;
}
