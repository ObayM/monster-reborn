#include "../decomp.h"

/* checks whether a card slot can be used against another slot, scanning the 6-entry table at 0x5dcf98 */
GAME_FN(0x56f5c0, CDECLCALL, uint32_t, sub_56f5c0, (uint32_t p1, int32_t p2, uint32_t p3, int32_t p4)) {
    uint32_t idx = CALL(Monster_Attribute, p1, p2) & 0xffff;
    if (idx == 0 || (int32_t)idx >= 7)
        return 0;
    if (p4 >= 5)
        return 0;
    if ((GAME_VAR(uint8_t, Place_Flags + (p3 & 1) * 0xd44 + p4 * 0x90) & 2) == 0)
        return 0;
    if (p2 >= 5)
        return 0;
    if ((GAME_VAR(uint8_t, Place_Flags + (p1 & 1) * 0xd44 + p2 * 0x90) & 2) == 0)
        return 0;
    uint32_t a = 0x5dcf98;
    uint32_t b = 0x5dcf98 + idx * 2;
    do {
        int32_t v = (int32_t)GAME_VAR(int16_t, a);
        uint32_t r = CALL(Place_HasActive, p3, p4, v);
        if (r != 0 && GAME_VAR(int16_t, b) != 0)
            return 1;
        a += 0x10;
        b += 0x10;
    } while ((int32_t)a < 0x5dcff8);
    return 0;
}
