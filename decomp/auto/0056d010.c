#include "../decomp.h"

/* Takes the first card in a player's hand that matches key out, moving the ones behind it over. */
GAME_FN(0x56d010, CDECLCALL, uint32_t, Hand_RemoveCard, (uint32_t player, uint32_t *key)) {
    uint32_t side = player & 1;
    uint32_t stride = side * 0xd44;
    uint8_t *hand_count = (uint8_t *)&Player_HandCount + stride;
    uint32_t *cards = (uint32_t *)((uint8_t *)&Player_Hand + stride);

    if (hand_count[0] == 0) {
        return 0;
    }

    uint32_t i = 0;
    do {
        uint32_t match;
        if ((int32_t)CALL(Duel_GetVersion) <= 1000) {
            match = ((cards[i] ^ *key) & 0xfff) == 0;
        } else {
            match = cards[i] == *key;
        }
        if (match) {
            /* the deck count sits in the next byte and is written back untouched */
            uint16_t counts = FIELD(uint16_t, hand_count, 0);
            counts = (uint16_t)((counts & 0xff00) | ((counts - 1) & 0xff));
            FIELD(uint16_t, hand_count, 0) = counts;

            for (uint32_t j = i; j < hand_count[0]; j++)
                CALL(Card_Copy, &cards[j], &cards[j + 1]);
            return 1;
        }
        i++;
    } while (i < hand_count[0]);
    return 0;
}
