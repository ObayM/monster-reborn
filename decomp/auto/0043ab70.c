#include "../decomp.h"

/* returns 0 if field 0x38 is in range 0x2a..0x2e, otherwise forwards to Selection_BuildEntryFlags */
GAME_FN(0x43ab70, THISCALL, uint32_t, DuelList_GetMark, (uint32_t thisPtr, uint32_t param_2)) {
    int32_t v = FIELD(int32_t, thisPtr, 0x38);
    if (v >= 0x2a && v <= 0x2e) {
        return 0;
    }
    return CALL(Selection_BuildEntryFlags, param_2);
}
