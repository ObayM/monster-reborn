#include "../types/duel.h"

/* Whether Relinquished may absorb a monster: it holds none yet, has a free spell zone for itself
 * and its effect is ready */
GAME_FN(0x57ff50, CDECLCALL, uint32_t, CanUse_Relinquished, (Effect *effect, uint32_t cause, uint32_t answer))
{
    uint32_t player = effect->player;
    uint32_t place = effect->place;

    if (answer != 0)
        return 0;
    if ((uint16_t)CALL(Place_FindAbsorbed, player, place) != 0xffff)
        return 0;
    if (CALL(Field_FindFreeSpellZone, player) == 0xffffffff)
        return 0;

    return PLACE_OF(player, place)->ready;
}
