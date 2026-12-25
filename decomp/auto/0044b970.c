#include "../decomp.h"

GAME_FN(0x44b970, CDECLCALL, int, Duel_IsMatch, (void)) {
    return (GAME_VAR(uint32_t, Duel_Mode) == 1) ? 1 : 0;
}
