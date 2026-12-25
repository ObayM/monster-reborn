#include "../types/duel.h"

GAME_FN(0x5b4fe0, CDECLCALL, uint32_t, Cpu_WantsLastWill, (Effect *effect)) {
    return PLAYER_OF(effect->player)->places[PLACE_ITSELF].state >> PLAYER_FLAG_LOST_MONSTER & 1;
}
