#include "../decomp.h"

/* per-state handler dispatch: runs the handler from the table at 0x5efbb0 indexed by the state byte */
GAME_FN(0x5bc700, CDECLCALL, uint32_t, StateDispatch_5bc700, (void)) {
    uint32_t fn = GAME_VAR(uint32_t, 0x5efbb0 + 4 * ((GAME_VAR(uint32_t, 0xa577fc) & 0xffff) >> 8));
    if (fn == 0) {
        uint32_t c = (uint8_t)(GAME_VAR(uint8_t, 0xa577fa) >> 2) & 0x30;
        uint32_t d = GAME_VAR(uint32_t, 0xa54e5c) & 0xfe4f;
        GAME_VAR(uint16_t, 0xa54e5c) = (uint16_t)(c | d);
        return 1;
    }
    if (GAME_VAR(uint8_t, 0xa577fa) & 0x10) {
        if (CALL_CDECL(0x5bd2d0) == 0)
            return 1;
    }
    if (CALL_CDECL(0x40ca70) == 0)
        CALL_CDECL(0x5aa490);
    if (CALL_CDECL(0x5bdc40) == 0 && CALL_CDECL(0x5b9ca0) == 0) {
        uint32_t idx = (GAME_VAR(uint32_t, 0xa577fc) & 0xffff) >> 8;
        if (CALL_THIS(GAME_VAR(uint32_t, 0x5efbb0 + 4 * idx), idx) != 0) {
            uint32_t v = GAME_VAR(uint32_t, 0xa577fc);
            uint32_t lo = v & 0xff;
            uint32_t d = ((v & 0xff00) + 0x100) ^ lo;
            GAME_VAR(uint16_t, 0xa577fe) &= 0xff;
            GAME_VAR(uint16_t, 0xa577fc) = (uint16_t)d;
        }
    }
    CALL_CDECL(0x569fc0);
    return 0;
}
