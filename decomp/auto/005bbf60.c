#include "../decomp.h"

/* 1 won, 2 lost, 3 draw, for the player on this screen */
GAME_FN(0x5bbf60, CDECLCALL, uint32_t, Duel_GetResult, (void)) {
    return (Duel_Phase >> 6) & 3;
}
