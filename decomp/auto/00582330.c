#include "../types/duel.h"

/* only while the other player has 3000 life points or less */
GAME_FN(0x582330, CDECLCALL, uint32_t, CanUse_MinorGoblinOfficial, (Effect *effect)) {
    return PLAYER_OF(1 - effect->player)->life <= 3000;
}
