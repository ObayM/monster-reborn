#include "../types/duel.h"

GAME_FN(0x5820e0, CDECLCALL, uint32_t, CanUse_Chimera, (Effect *effect)) {
    if (CALL(Field_CountFreeZones, effect->player) == 0)
        return 0;
    if (CALL(Player_CanSpecialSummon, effect->player) == 0)
        return 0;

    uint32_t kind = CALL(Card_Kind, effect->id);
    return (int32_t)CALL(Selection_Build, effect->player, kind, 0) > 0;
}
