#include "../types/duel.h"

GAME_FN(0x582ed0, CDECLCALL, uint32_t, CanUse_VanitysFiend, (Effect *effect, uint32_t unused, uint32_t trigger)) {
    if (trigger != 0) {
        return 0;
    }
    if (PLAYER_OF(effect->player)->hand_count == 0) {
        return 0;
    }
    return (int32_t)CALL(Field_CountActiveBoth, KIND_DARK_MAGICIAN_OF_CHAOS) <= 0;
}
