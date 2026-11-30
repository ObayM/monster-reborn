#include "../decomp.h"

/* counts entries in a player's list (player = arg & 1) whose Bits_Get20 of (word & 0xfff) equals the given 16-bit value */
GAME_FN(0x56a8e0, CDECLCALL, int32_t, sub_56a8e0_56a8e0, (uint32_t player, int32_t value)) {
    uint32_t base = (player & 1) * 0xd44;
    int32_t count = 0;
    int32_t i = 0;
    uint32_t p;
    if (GAME_VAR(uint8_t, 0xa55d6a + base) == 0) {
        return 0;
    }
    p = 0xa566f0 + base;
    do {
        uint32_t r = CALL_CDECL(0x4025d0, (uint32_t)(GAME_VAR(uint16_t, p) & 0xfff));
        if ((uint16_t)r == (uint16_t)value) {
            count++;
        }
        i++;
        p += 4;
    } while (i < (int32_t)GAME_VAR(uint8_t, 0xa55d6a + base));
    return count;
}
