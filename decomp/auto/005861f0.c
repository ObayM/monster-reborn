#include "../decomp.h"

/* Builds a bit mask from up to two looked-up values and applies it through sub_577a40 */
GAME_FN(0x5861f0, CDECLCALL, uint32_t, sub_5861f0_5861f0, (uint8_t *self))
{
    uint32_t flags = FIELD(uint16_t, self, 0x4);

    if ((flags & 0x4) != 0) {
        return 0;
    }

    uint32_t mask = 0;
    int32_t i = 0;

    if ((flags & 0xe000) != 0) {
        uint32_t *out = (uint32_t *)((uint8_t *)guest_frame() + 0x8);
        do {
            if (i >= 2) break;
            if (CALL_CDECL(0x583470, self, i, out) != 0) {
                uint32_t v = *out;
                uint32_t sh = (((v >> 8) & 0xffu) + (v << 4)) & 0x1fu;
                mask |= 1u << sh;
            }
            i++;
        } while (i < (int32_t)((uint32_t)FIELD(uint16_t, self, 0x4) >> 13));
    }

    CALL_CDECL(0x577a40, self, mask);
    return 0;
}
