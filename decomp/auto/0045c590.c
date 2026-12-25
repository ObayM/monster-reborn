#include "../decomp.h"

/* Where card number index of a player's hand is drawn: x in the low half of the result, y in the high half */
GAME_FN(0x45c590, CDECLCALL, uint64_t, Hand_GetCardPos, (uint32_t player, int32_t index)) {
    uint32_t own = (player == (~Duel_Seats & 1));
    int32_t width = Hand_Width[player];
    int32_t count = Hand_CardCount[player];

    /* the viewer's own hand spreads to the left, the other player's to the right */
    int32_t spread = own ? width : (int32_t)(0u - (uint32_t)width);
    uint32_t x = Place_HandPos[own * 2] + (uint32_t)(spread / 2);

    if (count > 1) {
        int32_t step = index;
        if (own) step = (int32_t)(0u - (uint32_t)step);
        x += (uint32_t)((int32_t)((uint32_t)width * (uint32_t)step) / (count - 1));
    }

    return (uint64_t)Place_HandPos[own * 2 + 1] << 32 | x;
}
