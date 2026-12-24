#include "../decomp.h"

/* returns the current file position relative to a stored base offset */
GAME_FN(0x493630, THISCALL, uint32_t, File_GetRelativePosition_493630, (uint8_t *self)) {
    uint32_t handle = *(uint32_t *)(self - 0x34);
    uint32_t pos = CALL_STD(GAME_VAR(uint32_t, 0x5da19c), handle, 0u, 0u, 1u);
    return pos - *(uint32_t *)(self - 0x8);
}
