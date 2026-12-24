#include "../decomp.h"

/* calls a handler when bitfield 0x1000 (but not 0x2000) is set in the word at param_1+2 */
GAME_FN(0x5833d0, CDECLCALL, uint32_t, sub_5833d0, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    if ((FIELD(uint16_t, param_1, 2) & 0x3000) == 0x1000)
        return CALL_CDECL(0x580600, param_1, param_2, param_3);
    return 1;
}
