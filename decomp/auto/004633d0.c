#include "../decomp.h"

/* clears slot state for index param_2 via helper 0x4655d0 */
GAME_FN(0x4633d0, THISCALL, void, sub_4633d0, (uint32_t self, int32_t idx)) {
    if (idx != 3) {
        CALL_THIS(0x4655d0, self, idx, 7, 0, 0);
        CALL_THIS(0x4655d0, self, idx, 2, 0, 1);
        FIELD(uint32_t, self, 0x100 + idx * 4) = 0;
        return;
    }
    CALL_THIS(0x4655d0, self, 3, 1, 0, 0);
}
