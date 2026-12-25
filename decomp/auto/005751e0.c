#include "../types/duel.h"

/* switches a monster's position, taking the card's kind from the effect on the chain */
GAME_FN(0x5751e0, CDECLCALL, uint32_t, Effect_SwitchPosition,
        (Effect *effect, uint32_t side, int32_t idx, uint32_t face_up, uint32_t allow_flip)) {
    return CALL(Monster_SwitchPositionBy, side, idx, face_up, allow_flip, effect->id);
}
