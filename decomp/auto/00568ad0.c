#include "../types/duel.h"

/* the index of a card with this serial number in a player's graveyard, or -1 */
GAME_FN(0x568ad0, CDECLCALL, int, Grave_FindCopy, (uint32_t player, int32_t serial)) {
    Player *self = PLAYER_OF(player);
    uint8_t count = self->grave_count;

    if (count == 0) {
        return -1;
    }
    for (uint32_t i = 0; i < count; i++) {
        if (Card_Serial(self->grave[i].word) == (uint32_t)serial) {
            return (int)i;
        }
    }
    return -1;
}
