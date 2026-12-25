#include "../decomp.h"
#include "../types/duel.h"

/* Needs a monster in a graveyard */
GAME_FN(0x583340, CDECLCALL, uint32_t, CanUse_DealOfPhantom, (Effect *effect, uint32_t target, int32_t part)) {
    if (part != 0)
        return 0;
    return (int32_t)CALL(Grave_CountMonsters, effect->player) > 0;
}
