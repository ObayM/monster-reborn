#include "../types/duel.h"

GAME_FN(0x581c30, CDECLCALL, uint32_t, CanUse_ShallowGrave, (Effect *effect)) {
    if (!CALL(Player_CanSpecialSummon, effect->player)) return 0;
    for (uint32_t player = 0; player < 2; player++) {
        if (!CALL(Field_CountFreeZones, player)) return 0;
        uint32_t kind = CALL(Card_Kind, effect->id);
        if (!CALL(Selection_Build, player, kind, 0)) return 0;
    }
    return 1;
}
