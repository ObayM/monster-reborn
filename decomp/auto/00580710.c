#include "../types/duel.h"

/* Monster Reborn: needs a free monster zone, a special summon, no Call of the Dark in play and a monster to pick */
GAME_FN(0x580710, CDECLCALL, uint32_t, CanUse_MonsterReborn, (Effect *effect)) {
    uint32_t player = effect->player;

    if (CALL(Field_CountFreeZones, player) == 0)
        return 0;
    if (CALL(Player_CanSpecialSummon, player) == 0)
        return 0;
    if ((int32_t)CALL(Field_CountActiveBoth, KIND_CALL_OF_THE_DARK) > 0)
        return 0;

    uint32_t kind = CALL(Card_Kind, effect->id);
    return (int32_t)CALL(Selection_Build, player, kind, 0) > 0;
}
