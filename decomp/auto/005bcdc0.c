#include "../decomp.h"

/* wrapper: builds a flag word (bit0 = param_3, bit1 = param_4) and calls 0x5bcc70(param_1, 1, param_2, flags); returns 0 if param_2 is NULL */
GAME_FN(0x5bcdc0, CDECLCALL, uint32_t, sub_5bcdc0, (uint32_t param_1, int32_t param_2, int32_t param_3, int32_t param_4)) {
    uint32_t flags;
    if (param_2 == 0) {
        return 0;
    }
    flags = 0;
    if (param_3 != 0) {
        flags = 1;
    }
    if (param_4 != 0) {
        flags |= 2;
    }
    return CALL_CDECL(0x5bcc70, param_1, 1, param_2, flags);
}
