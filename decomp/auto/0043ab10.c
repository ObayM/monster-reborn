#include "../decomp.h"

/* returns a count derived from two pointers for state values 0x2a..0x2e, otherwise delegates to Selection_GetCount */
GAME_FN(0x43ab10, THISCALL, int32_t, DuelList_GetCount, (uint8_t *self)) {
    int32_t state = (int32_t)FIELD(uint32_t, self, 0x38);

    if (state >= 0x2a && state <= 0x2e) {
        uint32_t start = FIELD(uint32_t, self, 0x1ac);
        if (start == 0) {
            return 0;
        }
        uint32_t end = FIELD(uint32_t, self, 0x1b0);
        return (int32_t)(end - start) >> 2;
    }

    return (int32_t)CALL_THIS(AT_Selection_GetCount, self);
}
