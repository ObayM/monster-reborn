#include "../decomp.h"

/* Builds a bitmask from flagged entries and forwards it to 0x577a40. */
GAME_FN(0x5909a0, CDECLCALL, uint32_t, sub_5909a0_5909a0, (uint8_t *base)) {
    uint16_t flags = FIELD(uint16_t, base, 4);
    if ((flags & 4u) != 0)
        return 0;
    if ((flags & 0xe000u) != 0x4000u)
        return 0;

    uint32_t mask = 0;
    int32_t index = 0;
    if ((flags & 0xe000u) != 0) {
        do {
            uint32_t r = CALL_CDECL(0x583440, base, index);
            uint32_t present = CALL_CDECL(0x583470, base, index, 0);
            if (present != 0) {
                uint32_t shift = ((r >> 8) & 0xffu) + (r << 4);
                mask |= 1u << (shift & 0x1fu);
            }
            index++;
            flags = FIELD(uint16_t, base, 4);
        } while (index < (int32_t)((uint32_t)flags >> 13));
    }

    CALL_CDECL(0x577a40, base, mask);
    return 0;
}
