#include "../decomp.h"

/* returns the high byte of the 16-bit global at 0xa55c8a */
GAME_FN(0x599840, CDECLCALL, uint32_t, GetHighByte_a55c8a_599840, (void)) {
    return (uint32_t)GAME_VAR(uint16_t, 0xa55c8a) >> 8;
}
