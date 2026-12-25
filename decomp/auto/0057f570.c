#include "../types/duel.h"

GAME_FN(0x57f570, CDECLCALL, uint32_t, CanUse_PayForDeckTop, (Effect *effect)) {
    if (effect->part != 2) return 1;
    return (uint32_t)PLAYER_OF(effect->player)->life > 500 ? 2 : 0;
}
