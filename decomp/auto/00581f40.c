#include "../decomp.h"

/* checks whether the unit/player at param has the required slot/state flags */
GAME_FN(0x581f40, CDECLCALL, uint32_t, Unit_HasStateFlag_581f40, (uint8_t *param)) {
    uint32_t bit = param[2] & 1;
    if (CALL_CDECL(0x569d90, 1 - bit, 0, 0) == 0) {
        return 0;
    }
    if ((int32_t)CALL_CDECL(0x5699a0, bit, 0x22) > 0) {
        return 1;
    }
    if ((int32_t)CALL_CDECL(0x5699a0, bit, 0x4ba) > 0) {
        return 1;
    }
    return (int32_t)CALL_CDECL(0x5699a0, bit, 0x7f2) > 0;
}
