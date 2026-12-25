#include "../decomp.h"

GAME_FN(0x48d6a0, THISCALL, void, sub_48d6a0, (void *self, uint32_t value)) {
    *(uint32_t *)((char *)self + 0x14) = value;
    if (value == 0) {
        CALL(SetGlobalField_44ba70, 1);
        return;
    }
    CALL(SetGlobalField_44ba70, 8);
}
