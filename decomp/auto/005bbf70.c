#include "../types/duel.h"

/* all five pieces of Exodia in the hand */
GAME_FN(0x5bbf70, CDECLCALL, uint32_t, Player_HasExodia, (uint32_t player)) {
    if (CALL(Hand_CountKind, player, KIND_RIGHT_LEG_OF_THE_FORBIDDEN_ONE) == 0) return 0;
    if (CALL(Hand_CountKind, player, KIND_LEFT_LEG_OF_THE_FORBIDDEN_ONE) == 0) return 0;
    if (CALL(Hand_CountKind, player, KIND_RIGHT_ARM_OF_THE_FORBIDDEN_ONE) == 0) return 0;
    if (CALL(Hand_CountKind, player, KIND_LEFT_ARM_OF_THE_FORBIDDEN_ONE) == 0) return 0;
    return CALL(Hand_CountKind, player, KIND_EXODIA_THE_FORBIDDEN_ONE) != 0;
}
