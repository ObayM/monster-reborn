#include "../types/duel.h"

/* Tremendous Fire: 1000 damage to the other player, 500 to the one who played it */
GAME_FN(0x585130, CDECLCALL, uint16_t, Run_TremendousFire, (Effect *effect)) {
    if (effect->negated)
        return 0;

    uint32_t player = effect->player;
    CALL(Player_TakeDamage, 1 - player, 1000);
    player = effect->player;   /* read again, the first call may have changed it */
    CALL(Player_TakeDamage, player, 500);
    return 0;
}
