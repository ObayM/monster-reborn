#include "../types/duel.h"

GAME_FN(0x570af0, CDECLCALL, uint32_t, Player_CanSpecialSummonTokens, (uint32_t player)) {
    Place *self = PLACE_OF(player, PLACE_ITSELF);
    if (self->state & 1 << PLAYER_FLAG_NO_SPECIAL_SUMMON) {
        return 0;
    }
    if (CALL(Field_CountActiveBoth, KIND_VANITYS_FIEND) != 0) {
        return 0;
    }
    return CALL(Field_CountActiveBoth, KIND_THE_LAST_WARRIOR_FROM_ANOTHER_PLANET) == 0;
}
