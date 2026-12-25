#include "../types/duel.h"

GAME_FN(0x57cb50, CDECLCALL, uint32_t, Cost_TributeItself, (Effect *effect))
{
    CALL(Place_Tribute, effect->player, effect->place);
    return 1;
}
