#include "../decomp.h"

/* set or clear a bit in the flags word of one of two per-player blocks (stride 0xd44) */
GAME_FN(0x5706b0, CDECLCALL, void, Player_SetFlagBit_5706b0, (uint32_t idx, uint32_t bit, int32_t set)) {
    uint32_t *p = (uint32_t *)(0xa56430 + (idx & 1) * 0xd44);
    if (set) {
        *p = *p | (1u << (bit & 31));
    } else {
        *p = *p & ~(1u << (bit & 31));
    }
}
