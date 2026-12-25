#include "../types/duel.h"

/* Horn of Heaven's cost is a tribute */
GAME_FN(0x57d870, CDECLCALL, uint32_t, Cost_HornOfHeaven, (Effect *effect)) {
    uint16_t target = (uint16_t)effect->value;
    CALL(Question_Tribute, effect->player, TABLE_SPOT(target >> 8 & 1, target >> 9 & 0xf), 1);
    return 1;
}
