#include "../types/duel.h"

GAME_FN(0x581e80, CDECLCALL, uint32_t, CanUse_GracefulDice, (Effect *effect)) {
    return (int32_t)CALL(Field_CountMonstersIf, effect->player, 1, 0) > 0;
}
