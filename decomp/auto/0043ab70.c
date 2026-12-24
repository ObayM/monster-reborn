#include "../decomp.h"

/* returns 0 if field 0x38 is in range 0x2a..0x2e, otherwise forwards to 0x40cb50 */
GAME_FN(0x43ab70, THISCALL, uint32_t, sub_43ab70, (uint32_t thisPtr, uint32_t param_2)) {
    int32_t v = FIELD(int32_t, thisPtr, 0x38);
    if (v >= 0x2a && v <= 0x2e) {
        return 0;
    }
    return CALL_CDECL(0x40cb50, param_2);
}
