#include "../decomp.h"

/* returns the high byte of the 16-bit global at Ask_RunStep */
GAME_FN(0x599840, CDECLCALL, uint32_t, GetHighByte_a55c8a, (void)) {
    return (uint32_t)GAME_VAR(uint16_t, Ask_RunStep) >> 8;
}
