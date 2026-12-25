#include "../decomp.h"

GAME_FN(0x44b980, CDECLCALL, uint32_t, Duel_IsNetGame, (void)) {
    return Duel_Mode == 3;
}
