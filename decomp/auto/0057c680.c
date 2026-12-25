#include "../types/duel.h"

/* asks the player for two monsters to pay as a tribute */
GAME_FN(0x57c680, CDECLCALL, uint32_t, Cost_TributeTwo, (Effect *effect)) {
    CALL(Question_Tribute, effect->player, 0xffff, 2);
    return 1;
}
