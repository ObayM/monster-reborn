#include "../types/duel.h"

GAME_FN(0x5897b0, CDECLCALL, uint16_t, Run_Waboku, (Effect *effect)) {
    if (!effect->negated)
        CALL(Player_ChangeFlag, effect->player, PLAYER_FLAG_NO_BATTLE_DAMAGE, 1);
    return 0;
}
