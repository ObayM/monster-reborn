#include "../decomp.h"

/* dispatches on the top nibble of a handle: 1 -> 0x5c0730, 2 -> 0x5c1480 (with minimum of 5) */
GAME_FN(0x5c03d0, CDECLCALL, uint32_t, sub_5c03d0, (uint32_t a, int32_t b)) {
    if (GAME_VAR(uint8_t, 0xa53878) == 0) {
        return 0;
    }
    if ((a & 0xf0000000) == 0x10000000) {
        return CALL_CDECL(0x5c0730, &a);
    }
    if ((a & 0xf0000000) != 0x20000000) {
        return 0;
    }
    if (b < 5) {
        b = 5;
    }
    return CALL_CDECL(0x5c1480, &a, &b);
}
