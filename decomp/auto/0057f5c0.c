#include "../types/duel.h"

GAME_FN(0x57f5c0, CDECLCALL, uint32_t, CanUse_WhileFaceUp, (Effect *effect, uint32_t unused, Effect *cause)) {
    if (cause) return 0;
    return PLACE_OF(effect->player, effect->place)->face_up;
}
