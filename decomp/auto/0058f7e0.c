#include "../decomp.h"

GAME_FN(0x58f7e0, CDECLCALL, uint32_t, sub_58f7e0, (uint8_t *base)) {
    if (CALL_CDECL(0x583470, base, 0, 0) != 0) {
        uint32_t v = CALL_CDECL(0x583440, base, 0);
        uint32_t lo = v & 0xff;
        uint32_t hi = (v >> 8) & 0xff;
        uint32_t ret = CALL_CDECL(0x5751e0, base, lo, hi, 0, 0);
        return ret & 0xffff0000u;
    }
    return 0;
}
