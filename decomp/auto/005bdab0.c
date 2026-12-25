#include "../decomp.h"

GAME_FN(0x5bdab0, CDECLCALL, void, Net_SetLost, (void)) {
    Duel_Phase |= 0x20;
}
