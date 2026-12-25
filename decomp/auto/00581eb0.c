#include "../types/duel.h"

GAME_FN(0x581eb0, CDECLCALL, uint32_t, CanUse_SkullDice, (const Effect *effect)) {
    uint32_t player = effect->player ^ 1;
    return (int32_t)CALL(Field_CountMonstersIf, player, 1, 0) > 0;
}
