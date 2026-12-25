#include "../types/duel.h"

/* shuffles a player's deck; in old versions the computer also cheats its Exodia pieces near the top */
GAME_FN(0x568d80, CDECLCALL, void, Deck_Shuffle, (uint32_t player, int32_t times)) {
    uint32_t seat = player & 1;
    uint32_t counts = ADDR(Player_HandCount) + seat * 0xd44;
    uint32_t deck = ADDR(Player_Deck) + seat * 0x351 * 4;

    if (GAME_VAR(uint8_t, counts + 1) == 0)
        return;

    if ((int32_t)CALL(Duel_GetVersion) <= 0x3e8) {
        int32_t swaps = (int32_t)((uint32_t)(GAME_VAR(uint16_t, counts) >> 8) * (uint32_t)times);
        while (swaps > 0) {
            uint32_t a = CALL(Rand_Range, (uint32_t)(GAME_VAR(uint16_t, counts) >> 8));
            uint32_t b = CALL(Rand_Range, (uint32_t)(GAME_VAR(uint16_t, counts) >> 8));
            CALL(Card_Swap, deck + a * 4, deck + b * 4);
            swaps--;
        }
        if (IS_COMPUTER(player)) {
            CALL(Deck_PutNearTop, 1, KIND_RIGHT_LEG_OF_THE_FORBIDDEN_ONE, 0x14);
            CALL(Deck_PutNearTop, 1, KIND_LEFT_LEG_OF_THE_FORBIDDEN_ONE, 0x14);
            CALL(Deck_PutNearTop, 1, KIND_RIGHT_ARM_OF_THE_FORBIDDEN_ONE, 0x14);
            CALL(Deck_PutNearTop, 1, KIND_LEFT_ARM_OF_THE_FORBIDDEN_ONE, 0x14);
            CALL(Deck_PutNearTop, 1, KIND_EXODIA_THE_FORBIDDEN_ONE, 0x14);
        }
    } else {
        uint32_t count = (uint32_t)(GAME_VAR(uint16_t, counts) >> 8);
        if ((int32_t)(count - 1) < 0)
            return;
        uint32_t card = deck + (count - 1) * 4;
        uint32_t limit = count;
        uint32_t left = count;
        do {
            uint32_t r = CALL(Rand_Range, limit);
            CALL(Card_Swap, card, deck + r * 4);
            card -= 4;
            limit--;
            left--;
        } while (left != 0);
    }
}
