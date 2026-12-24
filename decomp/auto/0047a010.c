#include "../decomp.h"

/* handles a keyboard-down notification and captures the current keyboard state */
GAME_FN(0x47a010, THISCALL, uint32_t, Keyboard_UpdateState_47a010,
        (uint8_t *self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4))
{
    if (arg2 == 0x100) {
        FIELD(uint32_t, self, 0x0c) = 0x100;
        FIELD(uint32_t, self, 0x10) = arg3;
        CALL_STD(GAME_VAR(uint32_t, 0x5da2a8), (uint8_t *)self + 0x14);
    }
    return 0;
}
