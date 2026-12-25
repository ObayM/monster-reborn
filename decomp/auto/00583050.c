#include "../types/duel.h"

/* Needs a free spell zone and a copy of itself in the graveyard */
GAME_FN(0x583050, CDECLCALL, uint32_t, CanUse_DarkNecrofear, (Effect *effect)) {
    if (effect->part != 2) {
        return 0;
    }

    if ((int32_t)CALL(Field_FindFreeSpellZone, effect->player) < 0) {
        return 0;
    }

    return (int32_t)CALL(Grave_FindCopy, effect->player, (int32_t)((effect->flags & 0x1fe0) >> 5)) >= 0;
}
