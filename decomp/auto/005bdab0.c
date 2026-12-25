#include "../types/duel.h"

GAME_FN(0x5bdab0, CDECLCALL, void, Net_SetLost, (void)) {
    DUEL.phase.net_lost = 1;
}
