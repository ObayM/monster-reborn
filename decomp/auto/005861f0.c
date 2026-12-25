#include "../decomp.h"

/* Builds a bit mask from up to two looked-up values and applies it through Field_ReturnToHandBy */
GAME_FN(0x5861f0, CDECLCALL, uint16_t, sub_5861f0, (uint8_t *self))
{
    uint8_t *obj = self;
    uint32_t flags = FIELD(uint16_t, obj, 0x4);

    if ((flags & 0x4) != 0) {
        return 0;
    }

    uint32_t mask = 0;
    int32_t i = 0;

    if ((flags & 0xe000) != 0) {
        uint32_t *out = (uint32_t *)&self;   /* the looked-up value lands in the argument slot */
        do {
            if (i >= 2) break;
            if (CALL(sub_583470, obj, i, out) != 0) {
                uint32_t v = *out;
                uint32_t sh = (((v >> 8) & 0xffu) + (v << 4)) & 0x1fu;
                mask |= 1u << sh;
            }
            i++;
        } while (i < (int32_t)((uint32_t)FIELD(uint16_t, obj, 0x4) >> 13));
    }

    CALL(Field_ReturnToHandBy, obj, mask);
    return 0;
}
