#include "../types/duel.h"

GAME_FN(0x582250, CDECLCALL, uint32_t, CanUse_DesGardius, (Effect *effect)) {
    return CALL(Deck_CountKind, effect->player, KIND_THE_MASK_OF_REMNANTS) != 0;
}
