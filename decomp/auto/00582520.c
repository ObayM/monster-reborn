#include "../types/duel.h"

/* whether an effect may switch its target to the card lying in this place */
GAME_FN(0x582520, CDECLCALL, uint32_t, Effect_CanRetarget, (Effect *effect, uint32_t player, uint32_t place)) {
    if (!effect || !PLACE_OF(player, place)->card.id) return 0;
    if (CALL(Effect_GetTarget, effect, 0) == TABLE_SPOT(player & 0xff, place & 0xff)) return 0;
    return CALL(Effect_IsTarget, effect, player, place);
}
