#include "../decomp.h"

GAME_FN(0x570710, CDECLCALL, void, Place_SetFlag, (uint32_t side, int32_t slot, uint32_t bit, int32_t set)) {
    uint32_t *p = (uint32_t *)(ADDR(Place_State) + (uint32_t)slot * 0x90 + (side & 1) * 0xd44);
    if (set != 0) {
        *p = *p | (1u << (bit & 31));
    } else {
        *p = *p & ~(1u << (bit & 31));
    }
}
