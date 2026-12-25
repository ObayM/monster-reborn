#include "../types/duel.h"

/* eases the hand entries toward the targets from Hand_GetCardPos, lifting the card being dragged out of its row */
static uint32_t ease_toward(uint32_t cur, uint32_t target)
{
    uint32_t scaled = (cur - target) * 3u;
    uint32_t correction = (0u - (scaled >> 31)) & 3u;
    uint32_t quotient = scaled + correction;

    quotient = (quotient >> 2) | ((quotient & 0x80000000u) ? 0xc0000000u : 0u);
    return quotient + target;
}

GAME_FN(0x45c8b0, CDECLCALL, void, Hand_EaseCardPositions, (void)) {
    uint32_t spot[4] = { 0, 0, 0, 0xffffffff };
    uint32_t picked_player = 0xffffffff;
    uint32_t picked_index;

    /* the spot word: bit 0 is the player, bits 1-5 the place, bits 6-13 the card in it */
    if (Cursor_CardObject != 0) {
        uint16_t *out = (uint16_t *)CALL(CardView_GetSpot, Cursor_CardObject, spot);
        uint16_t word = *out;
        if ((word >> 1 & 0x1f) == PLACE_HAND) {
            picked_player = word & 1;
            spot[3] = (word >> 6) & 0xff;
        }
    }
    picked_index = spot[3];

    for (uint32_t player = 0; player < 2; player++) {
        for (int32_t card = 0; card < Hand_CardCount[player]; card++) {
            int32_t *entry = (int32_t *)(Hand_PositionsFirst[player * 4] + card * 8);
            uint64_t pos = CALL64(Hand_GetCardPos, player, card);
            int32_t x = (int32_t)pos;
            int32_t y = (int32_t)(pos >> 32);

            if (player == picked_player && card == picked_index) {
                y += (picked_player == SEATS.viewer) ? -32 : 32;
            }

            entry[0] = ease_toward(entry[0], x);
            entry[1] = ease_toward(entry[1], y);
        }
    }
}
