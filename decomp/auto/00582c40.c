#include "../types/duel.h"

GAME_FN(0x582c40, CDECLCALL, uint32_t, CanUse_TorrentialTribute, (Effect *effect, uint32_t unused, int32_t trigger)) {
    if (trigger == 0 && effect->index >= 5 && effect->index <= 7) {
        return 1;
    }
    return 0;
}
