#include "../decomp.h"

/* if field 0x1a8 isn't 0x100, forward arg to sub-object at +0x120 with 0 */
GAME_FN(0x4a9750, THISCALL, void, sub_4a9750, (uint8_t *self, uint32_t arg)) {
    if (FIELD(int32_t, self, 0x1a8) != 0x100) {
        CALL_THIS(0x4f64e0, self + 0x120, arg, 0);
    }
}
