#include "../types/duel.h"

/* wants Card Destruction when the opponent's hand holds something good, or its own Magic Thorn is at work */
GAME_FN(0x5b58b0, CDECLCALL, uint32_t, Cpu_WantsCardDestruction, (Effect *effect)) {
    if (PLAYER_OF(1 - effect->player)->hand_count < 2)
        return 0;
    if ((int32_t)CALL(Cpu_FindGoodCard, 1 - effect->player) >= 0)
        return 1;
    return CALL(Field_CountActive, effect->player, KIND_MAGIC_THORN) != 0;
}
