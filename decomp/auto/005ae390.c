#include "../decomp.h"

/* compares a per-side ushort stat against 500 * result of FUN_005699c0(0x436) */
GAME_FN(0x5ae390, CDECLCALL, uint32_t, sub_5ae390_5ae390, (uint32_t side)) {
    int32_t lim = (int32_t)CALL_CDECL(0x5699c0, 0x436) * 500;
    uint32_t v = GAME_VAR(uint16_t, 0xa55d64 + (side & 1) * 3396);
    return (int32_t)v > lim;
}
