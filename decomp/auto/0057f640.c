#include "../types/duel.h"

GAME_FN(0x57f640, CDECLCALL, int32_t, CanUse_ElegantEgotist, (Effect *effect)) {
    if (!CALL(Player_CanSpecialSummon, effect->player)) return 0;
    if (!CALL(Field_CountFreeZones, effect->player)) return 0;
    uint32_t harpies = CALL(Field_CountFaceUpBoth, KIND_CYBER_HARPIE_LADY);
    harpies += CALL(Field_CountFaceUpBoth, KIND_HARPIE_LADY);
    return harpies != 0;
}
