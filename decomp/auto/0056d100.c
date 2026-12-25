#include "../types/duel.h"

/* The place in a player's hand of the first card that matches key, or -1. */
GAME_FN(0x56d100, CDECLCALL, int32_t, Hand_FindCard, (uint32_t player, Card *key)) {
    Player *self = PLAYER_OF(player);
    if (self->hand_count == 0)
        return -1;
    for (uint32_t i = 0; ; i++) {
        uint32_t match;
        if ((int32_t)CALL(Duel_GetVersion) <= 1000)
            match = ((self->hand[i].word ^ key->word) & 0xfff) == 0;
        else
            match = self->hand[i].word == key->word;
        if (match)
            return (int32_t)i;
        if ((int32_t)(i + 1) >= (int32_t)self->hand_count)
            return -1;
    }
}
