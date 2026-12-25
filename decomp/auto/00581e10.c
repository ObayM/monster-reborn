#include "../types/duel.h"

/* Usable while this side's life points are above 1000 and the other player has a face-down card. */
GAME_FN(0x581e10, CDECLCALL, uint32_t, CanUse_SealOfTheAncients, (Effect *effect)) {
    uint32_t player = FIELD(uint8_t, effect, 2) & 1;
    if (PLAYER_OF(player)->life > 1000) {
        for (uint32_t place = 0; place <= PLACE_FIELD; place++) {
            Place *spot = PLACE_OF(player ^ 1, place);
            if (spot->card.id != 0 && !spot->face_up) return 1;
        }
    }
    return 0;
}
