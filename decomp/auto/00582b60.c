#include "../types/duel.h"

GAME_FN(0x582b60, CDECLCALL, uint32_t, CanUse_MonsterReincarnation, (Effect *effect, uint32_t unused, uint32_t flag)) {
    if (DUEL.phase.phase == PHASE_END) {
        uint32_t kind = CALL(Card_Kind, effect->id);
        return CALL(Selection_Build, effect->player, kind, 0) != 0;
    }

    if ((int32_t)CALL(Field_CountActiveBoth, KIND_DARK_MAGICIAN_OF_CHAOS) > 0) return 0;

    uint32_t target = flag != 0 ? effect->id : 0;
    return CALL(Hand_HasEnough, effect->player, 1, target, 1, 0) != 0;
}
