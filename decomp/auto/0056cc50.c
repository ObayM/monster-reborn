#include "../types/duel.h"

GAME_FN(0x56cc50, CDECLCALL, uint32_t, Banished_RemoveAt, (uint32_t player, int32_t index)) {
    Player *self = PLAYER_OF(player);
    Card *banished = self->banished;
    uint16_t *how = self->banished_how;
    /* the count shares its word with the flags byte above it, so it is changed as a whole */
    uint16_t *counts = (uint16_t *)&self->banished_count;

    uint16_t word = *counts;
    if (index >= (int32_t)(word & 0xff))
        return 0;
    *counts = (word & 0xff00) | ((word - 1) & 0xff);

    uint32_t count = (word - 1) & 0xff;
    int32_t i = index;
    while (i < (int32_t)count) {
        CALL(Card_Copy, &banished[i], &banished[i + 1]);
        how[i] = how[i + 1];
        i++;
        count = *counts & 0xff;
    }
    return 1;
}
