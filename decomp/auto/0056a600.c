#include "../decomp.h"

/* resets a table entry and applies two updates for a (row, column) pair */
GAME_FN(0x56a600, CDECLCALL, uint32_t, sub_56a600_56a600, (uint32_t param_1, uint32_t param_2)) {
    uint32_t sel = param_1 & 1;
    uint32_t offset = param_2 * 0x90 + sel * 0xd44;
    CALL_CDECL(0x56c640, 0x00a55d74u + offset, 0);
    CALL_CDECL(0x56a490, param_1, param_2);
    return CALL_CDECL(0x56a5c0, param_1, param_2);
}
