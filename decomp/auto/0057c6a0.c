#include "../types/duel.h"

/* the card itself is the tribute */
GAME_FN(0x57c6a0, CDECLCALL, uint32_t, Cost_TributeAnother, (Effect *effect)) {
    CALL(Question_Tribute, effect->player, TABLE_SPOT(effect->player, effect->place), 1);
    return 1;
}
