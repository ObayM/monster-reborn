#include "../decomp.h"

/* sets up a small record at 0xa5506a: a 16-bit value, two 16-bit values read from pointers, and flags word 7 */
GAME_FN(0x40cdb0, CDECLCALL, void, sub_40cdb0, (uint32_t a, uint16_t *p2, uint16_t *p3)) {
    uint16_t old = GAME_VAR(uint16_t, 0xa5506a);
    GAME_VAR(uint16_t, 0xa5506a) = (uint16_t)((old & 0xff07) | 6);
    GAME_VAR(uint32_t, 0xa5506c) = a & 0xffff;
    GAME_VAR(uint16_t, 0xa55070) = *p2;
    uint16_t v = *p3;
    GAME_VAR(uint16_t, 0xa55072) = v;
    GAME_VAR(uint16_t, 0xa5506a) = 7;
}
