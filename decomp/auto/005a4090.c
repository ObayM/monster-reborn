#include "../decomp.h"

/* dispatches through a handler table indexed by the high byte of a state word; on nonzero result advances that state */
GAME_FN(0x5a4090, CDECLCALL, uint32_t, sub_5a4090_5a4090, (uint32_t param_1)) {
    uint32_t idx = (uint32_t)GAME_VAR(uint16_t, 0xa577fa) >> 8;
    uint32_t fn = GAME_VAR(uint32_t, 0x5efa68 + idx * 4);
    if (fn == 0) {
        return 1;
    }
    if (CALL_CDECL(fn, param_1) != 0) {
        uint32_t w = GAME_VAR(uint16_t, 0xa577fa);
        uint32_t lo = GAME_VAR(uint8_t, 0xa577fa);
        GAME_VAR(uint16_t, 0xa577fc) = GAME_VAR(uint16_t, 0xa577fc) & 0xff00;
        GAME_VAR(uint16_t, 0xa577fa) = (uint16_t)(((w & 0xff00) + 0x100) ^ lo);
    }
    return 0;
}
