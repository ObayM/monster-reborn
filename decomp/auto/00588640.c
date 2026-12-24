#include "../decomp.h"

/* builds a bitmask from indexed lookups and applies it via sub_576940 when the field at +4 has type 0x6000 */
GAME_FN(0x588640, CDECLCALL, uint16_t, sub_588640_588640, (uint8_t *base)) {
    uint8_t *p = base;
    uint16_t flags = *(uint16_t *)(p + 4);
    if ((flags & 4) != 0 || (flags & 0xe000) != 0x6000)
        return 0;

    uint32_t mask = 0;
    if ((flags & 0xe000) != 0) {
        int32_t i = 0;
        do {
            uint32_t *out = (uint32_t *)((uint8_t *)guest_frame() + 0x10);
            if (CALL_CDECL(0x583470, (uint32_t)p, i, (uint32_t)out) == 0)
                return 0;
            uint32_t v = *(volatile uint32_t *)out;
            uint32_t sh = ((v >> 8) & 0xff) + (v << 4);
            mask |= 1u << (sh & 31);
            i++;
        } while (i < (int32_t)((uint32_t)(*(volatile uint16_t *)(p + 4)) >> 13));
    }

    CALL_CDECL(0x576940, (uint32_t)p, mask);
    return 0;
}
