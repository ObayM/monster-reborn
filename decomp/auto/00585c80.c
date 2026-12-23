#include "../decomp.h"

/* checks a unit against lookup table flags keyed by two bytes of a looked-up cell and dispatches an action */
GAME_FN(0x585c80, CDECLCALL, uint32_t, sub_585c80, (uint8_t *self)) {
    uint32_t out = (uint32_t)self;
    uint32_t lo, hi, id, v;

    if ((FIELD(uint8_t, self, 0x4) & 4) != 0)
        return 0;
    if (CALL_CDECL(0x583470, (uint32_t)self, 0, (uint32_t)&out) == 0)
        return 0;
    lo = out & 0xff;
    hi = (out >> 8) & 0xff;
    if ((*(uint16_t *)(0xa55d74 + hi * 0x90 + (lo & 1) * 0xd44) & 0xfff) == 0)
        return 0;
    id = CALL_CDECL(0x4022e0, (uint32_t)FIELD(uint16_t, self, 0)) & 0xffff;
    if (id == 0x3ff || id == 0x4bb) {
        if (CALL_CDECL(0x583510, (uint32_t)self, lo, hi) == 0)
            return 0;
    }
    v = CALL_CDECL(0x577880, (uint32_t)self, lo, hi);
    return v & 0xffff0000;
}
