#include "../types/net.h"

GAME_FN(0x5bdb20, CDECLCALL, void, Net_Reset, (void)) {
    CALL(MemZero, &NET, sizeof(NET));
    DUEL.phase.net_lost = 0;
}
