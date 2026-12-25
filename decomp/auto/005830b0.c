#include "../types/duel.h"

GAME_FN(0x5830b0, CDECLCALL, uint32_t, CanUse_Gilasaurus, (Effect *effect)) {
    uint32_t side = 1 - effect->player;
    if (!CALL(Selection_Build, side, CALL(Card_Kind, effect->id), 0))
        return 0;
    if ((int32_t)CALL(Field_CountFreeZones, side) <= 0)
        return 0;
    return CALL(Player_CanSpecialSummon, side) != 0;
}
