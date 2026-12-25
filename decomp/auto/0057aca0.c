#include "../types/duel.h"

/* the virus takes a monster whose calculated stat is 1000 or less */
GAME_FN(0x57aca0, CDECLCALL, int32_t, Target_CrushCard, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;
    if (!CALL(Place_CanTribute, effect->player, player, place)) {
        return 0;
    }
    if (effect->player != player && !PLACE_OF(player, place)->face_up) {
        return 0;
    }
    uint8_t *stats = (uint8_t *)guest_frame() + 0xc;
    CALL(Monster_CalcStats, player, place, stats);
    if (*(int32_t *)(stats + 4) <= 1000 && stats[3] == 0x02) {
        return 1;
    }
    return 0;
}
