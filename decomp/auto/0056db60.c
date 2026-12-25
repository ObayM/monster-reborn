#include "../decomp.h"

/* find index of first entry in a player's list whose type nibble is 3 or 11..13 and whose tag bits (0xe000) match */
GAME_FN(0x56db60, CDECLCALL, int32_t, FindEntryByTag_56db60, (uint32_t side, int32_t slot, uint32_t tag)) {
    uint32_t off = (side & 1) * 0xd44 + (uint32_t)slot * 0x90;
    int32_t count = GAME_VAR(uint16_t, Place_LinkCount + off);
    int32_t i = 0;
    uint32_t p = Place_LinkKind + off;
    if (count > 0) {
        do {
            uint32_t t = GAME_VAR(uint8_t, p) & 0xf;
            uint16_t w = GAME_VAR(uint16_t, p - 0x40);
            if (t == 3 || (t > 10 && t <= 13)) {
                if ((uint16_t)(w & 0xe000) == (uint16_t)tag)
                    return i;
            }
            i++;
            p += 2;
        } while (i < count);
    }
    return -1;
}
