#include "../decomp.h"

/* returns a category value: 9 or 8 for special ids 0x15/0x16, else the top 3 bits of another field */
GAME_FN(0x402650, CDECLCALL, uint32_t, sub_402650, (uint32_t param_1)) {
    uint32_t id = CALL_CDECL(0x4025d0, param_1) & 0xffff;
    if (id == 0x15) {
        return 9;
    }
    if (id == 0x16) {
        return 8;
    }
    return CALL_CDECL(0x4025f0, param_1) >> 0x1d;
}
