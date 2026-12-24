#include "../decomp.h"

/* reads bit 24 of a dword in a two-entry table selected by bit 0 of byte 2 of the object */
GAME_FN(0x5b4fe0, CDECLCALL, uint32_t, Flag_GetBit24_5b4fe0, (uint8_t *param)) {
    uint32_t sel = (uint32_t)*(uint8_t *)(param + 2) & 1u;
    uint32_t v = *(uint32_t *)(0xa56430u + sel * 0xd44u);
    return (v >> 24) & 1u;
}
