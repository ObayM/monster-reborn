#include "../types/duel.h"

GAME_FN(0x582860, CDECLCALL, uint32_t, CanUse_IfListed, (Effect *effect)) {
    uint32_t kind = CALL(Card_Kind, effect->id, 0);
    return CALL(Selection_Build, effect->player, kind, 0) != 0;
}
