#include "../decomp.h"

GAME_FN(0x570710, CDECLCALL, void, Place_SetFlag, (uint32_t player, int32_t place, uint32_t flag, int32_t set)) {
    uint32_t *state = (uint32_t *)(ADDR(Place_State) + (uint32_t)place * 0x90 + (player & 1) * 0xd44);
    if (set != 0) {
        *state = *state | (1u << (flag & 31));
    } else {
        *state = *state & ~(1u << (flag & 31));
    }
}
