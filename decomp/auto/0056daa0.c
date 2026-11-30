#include "../decomp.h"

/* counts entries of a player's zone whose type nibble is 3 or 11..13 and whose card id equals the given value */
GAME_FN(0x56daa0, CDECLCALL, int32_t, Zone_CountCardId_56daa0, (uint32_t side, int32_t slot, int16_t id)) {
    uint32_t s = side & 1;
    int32_t n = 0;
    int32_t cnt = 0;
    uint32_t base = (uint32_t)slot * 0x90 + s * 0xd44;
    if (GAME_VAR(uint16_t, 0xa55d7e + base) == 0)
        return 0;
    uint32_t p = 0xa55dc0 + base;
    do {
        uint32_t t = GAME_VAR(uint8_t, p) & 0xf;
        uint16_t c = GAME_VAR(uint16_t, p - 0x40);
        if (t == 3 || (t > 10 && t < 14)) {
            int16_t r = (int16_t)CALL_CDECL(0x4022e0, (uint32_t)c);
            if (r == id)
                cnt++;
        }
        n++;
        p += 2;
    } while (n < (int32_t)GAME_VAR(uint16_t, 0xa55d7e + base));
    return cnt;
}
