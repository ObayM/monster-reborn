#include "../decomp.h"

GAME_FN(0x5ba2d0, CDECLCALL, uint32_t, Chain_IsTheirs, (uint32_t p)) {
    if ((Duel_Phase & 0x10) == 0) {
        return 0;
    }
    uint32_t w = *(uint16_t *)(p + 2);
    uint32_t b = Duel_Seats;
    return ((w >> 14) ^ w ^ b) & 1;
}
