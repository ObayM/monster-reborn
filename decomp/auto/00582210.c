#include "../types/duel.h"

/* needs an attack-position monster on the other side, in main phase 1 */
GAME_FN(0x582210, CDECLCALL, uint32_t, CanUse_Makiu, (Effect *effect)) {
    if (DUEL.phase.phase != PHASE_MAIN1)
        return 0;
    return (int32_t)CALL(Field_CountMonstersIf, 1 - effect->player, 1, 0) > 0;
}
