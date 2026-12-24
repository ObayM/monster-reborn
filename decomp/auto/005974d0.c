#include "../decomp.h"

/* dispatch to one of two handlers based on a per-object flag and global config bits */
GAME_FN(0x5974d0, CDECLCALL, uint32_t, sub_5974d0, (uint32_t param_1, uint32_t param_2)) {
    uint32_t bits = ((uint32_t)GAME_VAR(uint8_t, 0xa54e5c) >> 1) & 3;
    uint32_t shift = ((uint8_t *)param_1)[2] & 1;
    if ((bits >> (shift & 31)) & 1) {
        return CALL_CDECL(0x5b3fa0, param_1, param_2, 0x430);
    }
    return CALL_CDECL(0x593440, param_1, param_2);
}
