#include "../decomp.h"

/* processes a packed value from sub_583470 via a table lookup, driving game calls; always returns 0 */
GAME_FN(0x584160, CDECLCALL, uint16_t, sub_584160, (uint8_t *base)) {
    if ((FIELD(uint8_t, base, 4) & 4) != 0)
        return 0;

    uint32_t out = (uint32_t)base;
    if (CALL_CDECL(0x583470, base, 0, &out) == 0)
        return 0;

    uint32_t low = out & 0xff;
    uint32_t high = (out >> 8) & 0xff;
    uint32_t idx = high * 0x90u + (low & 1u) * 0xd44u;

    uint32_t val = (uint32_t)*(uint16_t *)(0xa55d74u + idx) & 0xfffu;
    if (val == 0)
        return 0;

    if ((*(uint8_t *)(0xa55d7au + idx) & 2) != 0) {
        uint32_t r = CALL_CDECL(0x4025d0, val);
        if ((uint16_t)r != 0x15)
            return 0;
        CALL_CDECL(0x577880, base, low, high);
        return 0;
    }

    CALL_CDECL(0x575160, low, high, 1);
    CALL_CDECL(0x578430, low, val);
    CALL_CDECL(0x5b9170, low != 0 ? 0x80f1u : 0xf1u, 0xf, 0, 0);

    uint32_t r = CALL_CDECL(0x4025d0, val);
    if ((uint16_t)r == 0x15 && (FIELD(uint8_t, base, 4) & 0x10) == 0) {
        CALL_CDECL(0x577880, base, low, high);
        return 0;
    }
    CALL_CDECL(0x575160, low, high, 0);
    return 0;
}
