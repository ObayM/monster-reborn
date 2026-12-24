#include "../decomp.h"

/* returns 0 when slot availability checks succeed, 1 otherwise */
GAME_FN(0x5b5da0, CDECLCALL, uint32_t, sub_5b5da0_5b5da0, (uint32_t param_1)) {
    uint8_t flag = FIELD(uint8_t, (void *)param_1, 2) & 1;

    if (CALL_CDECL(0x5a0dd0, flag) == 0) {
        return 0;
    }

    if (CALL_CDECL(0x569d50, 1 - (uint32_t)flag) != 0) {
        if ((int32_t)CALL_CDECL(0x5afe90, flag) >= 0) {
            return 0;
        }
    }

    return 1;
}
