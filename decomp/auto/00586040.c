#include "../decomp.h"

/* builds a bitmask from card lookups and reports it via sub_576940; always returns 0 */
GAME_FN(0x586040, CDECLCALL, uint32_t, Card_BuildMask_586040, (uint8_t *obj)) {
    uint16_t flags = FIELD(uint16_t, obj, 4);
    if ((flags & 4) == 0) {
        uint32_t acc = 0;
        if ((flags & 0xe000) != 0) {
            int32_t i = 0;
            do {
                uint32_t out = 0;
                if (CALL_CDECL(0x583470, obj, i, &out) != 0) {
                    uint32_t lo = out & 0xff;
                    uint32_t hi = (out >> 8) & 0xff;
                    if (CALL_CDECL(0x59dc50, (uint16_t *)obj, lo, hi) != 0) {
                        acc |= 1u << (((lo << 4) + hi) & 31);
                    }
                }
                i++;
                flags = FIELD(uint16_t, obj, 4);
            } while (i < (int32_t)((uint32_t)flags >> 13));
        }
        CALL_CDECL(0x576940, (uint16_t *)obj, acc);
    }
    return 0;
}
