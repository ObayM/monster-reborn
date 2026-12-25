#include "../decomp.h"

GAME_FN(0x44b9b0, CDECLCALL, int32_t, Duel_IsMode6, (void)) {
    return Duel_Mode == 6;
}
