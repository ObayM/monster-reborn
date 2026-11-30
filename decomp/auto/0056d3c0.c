#include "../decomp.h"

/* returns bit 3 of the first dword of the per-player (0/1) record at 0xa56430 */
GAME_FN(0x56d3c0, CDECLCALL, uint32_t, Player_GetFlagBit3_56d3c0, (uint32_t idx)) {
    return (GAME_VAR(uint32_t, 0xa56430 + (idx & 1) * 0xd44) >> 3) & 1;
}
