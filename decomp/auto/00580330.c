#include "../types/duel.h"

/* Toon World needs its player to have more than 1000 life points */
GAME_FN(0x580330, CDECLCALL, uint32_t, CanUse_ToonWorld, (const Effect *effect)) {
    return PLAYER_OF(effect->player)->life > 1000;
}
