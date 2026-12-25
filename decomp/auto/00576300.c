#include "../decomp.h"

/* leaves only the places this card can do something to */
GAME_FN(0x576300, CDECLCALL, uint32_t, Field_KeepAffected, (uint32_t card, uint32_t spots, uint32_t extra)) {
    uint32_t kept = 0;
    for (uint32_t player = 0; player < 2; player++) {
        for (uint32_t place = 0; place < 11; place++) {
            uint32_t bit = 1u << (player * 16 + place);
            if (!(spots & bit)) continue;
            if (CALL(Card_CanPlay, card, player, place, extra) != 0) kept |= bit;
        }
    }
    return kept;
}
