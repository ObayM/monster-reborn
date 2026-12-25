#include "../types/duel.h"

/* Takes the first card in a player's banished pile that matches key out of it. */
GAME_FN(0x56cd20, CDECLCALL, uint32_t, Banished_RemoveCard, (uint32_t player, const Card *key)) {
    uint32_t side = player & 1;
    uint8_t *counts = (uint8_t *)&GAME_VAR(uint8_t, ADDR(Player_BanishedCount)) + side * 0xd44;
    uint32_t *entries = (uint32_t *)((uint8_t *)&Player_Banished + side * 0xd44);
    uint8_t count = *counts;
    uint32_t i = 0;

    if (count != 0) {
        do {
            int match;
            if ((int32_t)CALL(Duel_GetVersion) > 1000)
                match = (key->word == entries[i]);
            else
                match = (((entries[i] ^ key->word) & 0xfff) == 0);
            if (match)
                return CALL(Banished_RemoveAt, player, i);
            i++;
        } while ((int32_t)i < (int32_t)count);
    }
    return 0;
}
