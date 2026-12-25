#include "../decomp.h"
#include "../types/duel.h"

/* Needs two cards of kind 0x5f4 to choose from */
GAME_FN(0x583150, CDECLCALL, uint32_t, CanUse_Wroughtweiler, (Effect *effect)) {
    return (int32_t)CALL(Selection_Build, effect->player, 0x5f4, 0) >= 2;
}
