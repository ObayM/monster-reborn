#include "../types/duel.h"

GAME_FN(0x5bdac0, CDECLCALL, uint32_t, Net_IsLost, (void)) {
    return DUEL.phase.net_lost;
}
