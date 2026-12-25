#include "../types/duel.h"

/* only with more than 2000 life points */
GAME_FN(0x57f940, CDECLCALL, uint32_t, CanUse_NeedleBall, (Effect *effect)) {
    return PLAYER_OF(effect->player)->life > 2000;
}
