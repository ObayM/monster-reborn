#include "../types/card_tile.h"
#include "../types/side_deck.h"

/* Returns the card on the tile the mouse points at when it is not the one the details panel shows, and a deck row has cards */
GAME_FN(0x476230, THISCALL, int32_t, SideDeck_GetPointedCard, (SideDeck *self))
{
    /* an object inside Game, layout not worked out */
    uint8_t *game = (uint8_t *)(uintptr_t)self->game;
    uint8_t *table = game + 0x248;
    uint32_t *vtbl = (uint32_t *)*(uint32_t *)table;
    uint8_t *frame = (uint8_t *)guest_frame();
    CALL_THIS(vtbl[1], table, frame + 0x10, frame + 0x0c);

    CardTile *pointed = DeckTable_PointedTile;
    uint32_t shown_card = self->card_info.info.shown_card;
    for (int deck_row = 0; deck_row < 4; deck_row++) {
        Vector *row = &self->table.rows[deck_row];
        if (row->first == NULL)
            continue;
        if (((uint32_t)(row->last - row->first) & 0xfffffff0u) == 0)
            continue;
        if (pointed == NULL)
            continue;

        uint32_t pointed_card = FIELD(uint32_t, pointed, 0x50);
        if (shown_card != pointed_card)
            return (int32_t)pointed_card;
    }
    return -1;
}
