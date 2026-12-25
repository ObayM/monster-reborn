#include "../types/duel.h"

/* costs 500 life points and a free monster zone on the other side */
GAME_FN(0x57f9b0, CDECLCALL, uint32_t, CanUse_SkullArchfiend, (Effect *effect)) {
    uint32_t player = effect->player;

    if (PLAYER_OF(player)->life <= 500) {
        return 0;
    }
    return CALL(Field_CountFreeZones, 1 - player) != 0;
}
