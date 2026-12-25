#include "../types/duel.h"

/* empties one hand slot, leaving a gap until Hand_CloseGaps runs */
GAME_FN(0x56cfc0, CDECLCALL, void, Hand_EmptySlot, (uint32_t player, int32_t slot)) {
    Player *self = PLAYER_OF(player);
    if (slot < (int32_t)self->hand_count)
        self->hand[slot].id = 0;
}
