#include "../types/duel.h"

/* an opponent's monster to take and a free zone to put it in */
GAME_FN(0x580e80, CDECLCALL, uint32_t, CanUse_TakeControl, (Effect *effect)) {
    uint32_t player = effect->player;
    if (CALL(Field_CountMonsters, 1 - player) == 0)
        return 0;
    return CALL(Field_CountFreeZones, effect->player) != 0;
}
