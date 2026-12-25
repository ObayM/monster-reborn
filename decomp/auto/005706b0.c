#include "../decomp.h"

GAME_FN(0x5706b0, CDECLCALL, void, Player_SetFlag, (uint32_t idx, uint32_t bit, int32_t set)) {
    uint32_t *p = (uint32_t *)(ADDR(Player_State) + (idx & 1) * 0xd44);
    if (set) {
        *p = *p | (1u << (bit & 31));
    } else {
        *p = *p & ~(1u << (bit & 31));
    }
}
