#include "../decomp.h"

/* Validates a flag word, unpacks a 32-bit field, and invokes two checks. */
GAME_FN(0x584270, CDECLCALL, uint32_t, sub_584270, (uint8_t *p)) {
    uint16_t flags = FIELD(uint16_t, p, 4);

    if ((flags & 0x0004u) == 0 && (flags & 0xe000u) == 0x4000u) {
        uint32_t value = (uint32_t)FIELD(uint16_t, p, 6) |
                         ((uint32_t)FIELD(uint16_t, p, 8) << 16);

        uint32_t bit = (uint32_t)FIELD(uint8_t, p, 2);
        uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 8);
        *slot = value;
        bit &= 1u;

        uint32_t selector =
            ((value >> 12) & 1u) +
            (((value >> 24) & 0x7fu) * 2u);

        uint32_t r1 = CALL_CDECL(0x568ad0, bit, selector);
        if ((int32_t)r1 < 0) {
            return r1 & 0xffff0000u;
        }

        uint32_t bit2 = (uint32_t)FIELD(uint8_t, p, 2) & 1u;
        uint32_t r2 = CALL_CDECL(0x575d50, p, bit2, slot);
        return r2 & 0xffff0000u;
    }

    return 0;
}
