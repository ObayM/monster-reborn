#include "../decomp.h"

/* checks the object at param against the table at Place_Card and on a match runs two helper checks; low 16 bits of the result are always zero */
GAME_FN(0x585bf0, CDECLCALL, uint16_t, sub_585bf0, (uint32_t param)) {
    if ((*(uint8_t *)(uintptr_t)(param + 4u) & 4u) != 0)
        return 0;
    {
        uint32_t obj = param;
        if (CALL(sub_583470, obj, 0, &param) != 0) {
            uint32_t v = param;
            uint32_t lo = v & 0xffu;
            uint32_t hi = (v >> 8) & 0xffu;
            uint32_t off = hi * 0x90u + (lo & 1u) * 0xd44u;
            if ((*(const uint32_t *)(uintptr_t)(Place_Card + off) & 0xfffu) != 0 &&
                (*(const uint8_t *)(uintptr_t)(Place_Flags + off) & 2u) != 0) {
                if ((uint16_t)CALL(Monster_Race, lo, hi) == 1u)
                    CALL(Place_DestroyBy, obj, lo, hi);
            }
        }
    }
    return 0;
}
