#include "../types/duel.h"

GAME_FN(0x581600, CDECLCALL, uint32_t, CanUse_PainfulChoice, (Effect *effect)) {
    uint32_t kind = CALL(Card_Kind, effect->id);
    return (int32_t)CALL(Selection_Build, effect->player, kind, 0) >= 5;
}
