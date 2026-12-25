#include "../decomp.h"

GAME_FN(0x44b980, CDECLCALL, uint32_t, Duel_IsNetGame, (void)) {
    return GAME_VAR(uint32_t, Duel_Mode) == 3;
}
