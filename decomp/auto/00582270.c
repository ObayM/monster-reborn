#include "../decomp.h"

/* Checks whether a card/reference matches a location lookup and is valid */
GAME_FN(0x582270, CDECLCALL, uint32_t, sub_582270_582270, (uint8_t *p)) {
    uint32_t value = ((uint32_t)FIELD(uint16_t, p, 0x12) << 16) |
                     (uint32_t)FIELD(uint16_t, p, 0x10);
    uint32_t type = ((uint32_t)FIELD(uint16_t, p, 0x2) >> 6) & 0x3f;

    if (type != 0x15 && type != 0x1c)
        return 0;
    if ((value & 0x1e00) > 0x800)
        return 0;
    if ((value & 0x400000) != 0)
        return 0;
    if ((value & 0x3c0000) != 0x380000)
        return 0;

    {
        uint32_t location = CALL_CDECL(0x5687d0, value & 0xff);
        uint32_t low = location & 0xff;
        uint32_t mid = (location >> 8) & 0xff;
        uint32_t high = location >> 16;
        uint32_t entry = CALL_CDECL(0x5700f0, low, mid, high);
        uint32_t entry_word = *(uint32_t *)entry;
        uint32_t mismatch = ((entry_word >> 12) & 1) ^
                            ((uint32_t)FIELD(uint16_t, p, 0x2) & 1);

        if (mismatch != 0)
            return 0;

        if (CALL_CDECL(0x402690, (uint32_t)*(uint16_t *)entry & 0xfff) != 0)
            return 1;
    }

    return 0;
}
