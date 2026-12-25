#include "../types/deck_table.h"

/* calls the slot-4 virtual of a slot's badge ref, with the ref itself as this */
GAME_FN(0x464500, THISCALL, uint32_t, DeckTable_HideNewBadge, (DeckTable *self, int32_t slot))
{
    SharedRef *entry = (SharedRef *)self->badges.first + slot;
    return CALL_THIS(FIELD(uint32_t, (void *)entry->vtbl, 4), entry);
}
