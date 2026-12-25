#include "../types/duel.h"

GAME_FN(0x5816e0, CDECLCALL, uint32_t, CanUse_CallOfTheHaunted, (Effect *effect)) {
    if (CALL(Player_CanSpecialSummon, effect->player) == 0)
        return 0;
    if (CALL(Field_CountFreeZones, effect->player) == 0)
        return 0;
    uint32_t kind = CALL(Card_Kind, effect->id, 0);
    return (int32_t)CALL(Selection_Build, effect->player, kind, 0) > 0 ? 1u : 0u;
}
