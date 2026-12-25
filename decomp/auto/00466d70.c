#include "../types/deck_table.h"

/* calls the virtual method at index 1 of the tile being dragged out of the trunk */
GAME_FN(0x466d70, THISCALL, uint32_t, DeckTable_DropTrunkCard, (DeckTable *self, uint32_t arg))
{
    return VCALL(&self->trunk_card, 4);
}
