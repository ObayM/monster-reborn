#include "../decomp.h"

/* checks whether an object's state/type field at 0x10 is one of 4, 6, or 7 */
GAME_FN(0x413f10, THISCALL, uint32_t, AttackDisplay_IsBusy, (uint8_t *self)) {
    uint32_t v = FIELD(uint32_t, self, 0x10);
    if (v == 4 || v == 6 || v == 7) {
        return 1;
    }
    return 0;
}
