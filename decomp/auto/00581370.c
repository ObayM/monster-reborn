#include "../types/duel.h"

/* in the standby phase, while either player has a monster on the field */
GAME_FN(0x581370, CDECLCALL, uint32_t, CanUse_CurseOfFiend, (Effect *effect, Effect *cause, uint32_t when)) {
    if (when != 0)
        return 0;
    if (DUEL.phase.phase != PHASE_STANDBY)
        return 0;
    if ((int32_t)CALL(Field_CountMonsters, effect->player) > 0)
        return 1;
    return (int32_t)CALL(Field_CountMonsters, effect->player ^ 1) > 0;
}
