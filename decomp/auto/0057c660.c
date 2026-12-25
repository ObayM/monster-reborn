#include "../types/duel.h"

/* asks the player for one monster to pay as a tribute */
GAME_FN(0x57c660, CDECLCALL, uint32_t, Cost_TributeOne, (Effect *effect)) {
    CALL(Question_Tribute, effect->player, 0xffff, 1);
    return 1;
}
