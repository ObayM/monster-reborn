#include "../decomp.h"

GAME_FN(0x543ca0, THISCALL, uint32_t, GameFile_SaveVector, (uint32_t *self, uint32_t param_2, uint32_t *param_3)) {
    uint32_t offset = *(uint32_t *)((uint8_t *)param_3 + 4);
    uint32_t length;

    if (offset == 0) {
        length = 0;
    } else {
        length = *(uint32_t *)((uint8_t *)param_3 + 8) - offset;
    }

    return CALL_THIS(*(uint32_t *)((uint8_t *)(*self) + 4), self, param_2, offset, length);
}
