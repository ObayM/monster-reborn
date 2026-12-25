#include "../types/duel.h"

GAME_FN(0x44b970, CDECLCALL, int, Duel_IsMatch, (void)) {
    return Duel_Mode == MODE_MATCH;
}
