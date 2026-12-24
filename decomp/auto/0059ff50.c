#include "../decomp.h"

/* removes a table entry matching the key and clears a status flag bit */
GAME_FN(0x59ff50, CDECLCALL, void, sub_59ff50, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t found = CALL_CDECL(0x59ff90, param_1, param_2, param_3);
    if (found != 0) {
        CALL_CDECL(0x5ba490, found, 0, 0);
    }
    GAME_VAR(uint16_t, 0xa57804) &= 0xfffd;
}
