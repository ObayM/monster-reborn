#include "../types/duel.h"

/* a face-down monster counts as 1000, or 1900 above level 4 */
GAME_FN(0x5addc0, CDECLCALL, void, Cpu_GuessStats, (uint32_t player, int32_t idx, uint8_t *out)) {
    Place *place = PLACE_OF(player, idx);
    if (place->face_up) {
        CALL(Monster_CalcStats, player, idx, out);
        return;
    }
    uint16_t level = (uint16_t)CALL(Card_Level, place->card.id);
    uint32_t guess = level <= 4 ? 1000 : 0x76c;
    *(uint32_t *)(out + 4) = guess;
    *(uint32_t *)(out + 8) = guess;
    *(uint16_t *)(out + 2) = 0;
    *(uint16_t *)(out + 0) = 0;
}
