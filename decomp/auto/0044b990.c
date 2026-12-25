#include "../types/duel.h"

GAME_FN(0x44b990, CDECLCALL, uint32_t, Duel_IsMode5Or7, (void)) {
    return Duel_Mode == 5 || Duel_Mode == MODE_DEMO;
}
