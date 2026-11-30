#include "../decomp.h"

/* checks that slot flags are clear for (side, index), then returns whether FUN_00569e10 is nonzero */
GAME_FN(0x569f70, CDECLCALL, uint32_t, sub_569f70_569f70, (uint32_t side, int32_t idx)) {
    uint32_t a = side & 1;
    uint32_t off = a * 0x351 * 4 + (uint32_t)idx * 0x90;
    if ((GAME_VAR(uint32_t, 0xa55d74 + off) & 0xfff) != 0) {
        return 0;
    }
    return CALL_CDECL(0x569e10, side, idx) != 0;
}
