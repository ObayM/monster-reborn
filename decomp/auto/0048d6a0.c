#include "../decomp.h"

GAME_FN(0x48d6a0, THISCALL, void, Tutorial_SetLock, (void *self, uint32_t value)) {
    *(uint32_t *)((char *)self + 0x14) = value;
    if (value == 0) {
        CALL(DuelField_SetDrawMask, 1);
        return;
    }
    CALL(DuelField_SetDrawMask, 8);
}
