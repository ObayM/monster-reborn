#include "../types/duel.h"

/* gives the monster to the player who should have it, or destroys it when there's no room */
GAME_FN(0x5743f0, CDECLCALL, uint32_t, Monster_SettleController, (uint32_t player, int32_t place)) {
    if (PLACE_OF(player, place)->card.id == 0)
        return 0;
    uint32_t owner = CALL(Monster_GetController, player, place);
    if (owner == player)
        return 0;
    uint32_t zone = CALL(Field_FindFreeZone, owner);
    if (zone == 0xffffffff) {
        CALL(Place_Destroy, player, place, 1, 0);
        return 1;
    }
    CALL(Place_MoveTo, player, TABLE_SPOT(player & 0xff, place & 0xff), TABLE_SPOT(owner & 0xff, zone & 0xff));
    return 1;
}
