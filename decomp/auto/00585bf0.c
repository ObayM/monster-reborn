#include "../decomp.h"

/* checks the object at param against the table at 0xa55d74 and on a match runs two helper checks; low 16 bits of the result are always zero */
GAME_FN(0x585bf0, CDECLCALL, uint16_t, sub_585bf0, (uint32_t param)) {
    if ((*(uint8_t *)(uintptr_t)(param + 4u) & 4u) != 0)
        return 0;
    {
        uint32_t *out = (uint32_t *)((uint8_t *)guest_frame() + 0x10);
        if (CALL_CDECL(0x583470, param, 0, (uint32_t)(uintptr_t)out) != 0) {
            uint32_t v = *out;
            uint32_t lo = v & 0xffu;
            uint32_t hi = (v >> 8) & 0xffu;
            uint32_t off = hi * 0x90u + (lo & 1u) * 0xd44u;
            if ((*(const uint32_t *)(uintptr_t)(0xa55d74u + off) & 0xfffu) != 0 &&
                (*(const uint8_t *)(uintptr_t)(0xa55d7au + off) & 2u) != 0) {
                uint32_t r = CALL_CDECL(0x56f6d0, lo, hi);
                if ((r & 0xffffu) == 1u) {
                    r = CALL_CDECL(0x577880, param, lo, hi);
                }
                return r & 0xffff0000u;
            }
        }
    }
    return 0;
}
