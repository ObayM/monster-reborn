#include "../types/card_tile.h"
#include "../types/deck_table.h"
#include "../types/trunk_panel.h"

/* fills a visible line of the trunk list from the shown card at that scroll position */
GAME_FN(0x46d980, THISCALL, void, TrunkPanel_FillRow, (TrunkPanel *self, int32_t line)) {
    uint32_t top = VCALL(&self->scroll, 0x2c);
    int32_t index = top + line;

    DeckTable *table = (DeckTable *)self->table;
    CardEntry *entry = (CardEntry *)((SharedRef *)table->shown[DECK_ROW_TRUNK].first)[index].obj;
    CardTile *tile = (CardTile *)((SharedRef *)table->rows[DECK_ROW_TRUNK].first)[line].obj;
    uint32_t card = entry->card;
    tile->card = card;
    tile->sprite.card = card;

    table = (DeckTable *)self->table;
    tile = (CardTile *)((SharedRef *)table->rows[DECK_ROW_TRUNK].first)[line].obj;
    tile->base.active = 1;

    table = (DeckTable *)self->table;
    entry = (CardEntry *)((SharedRef *)table->shown[DECK_ROW_TRUNK].first)[index].obj;
    tile = (CardTile *)((SharedRef *)table->rows[DECK_ROW_TRUNK].first)[line].obj;
    tile->copies = entry->count;

    table = (DeckTable *)self->table;
    entry = (CardEntry *)((SharedRef *)table->shown[DECK_ROW_TRUNK].first)[index].obj;
    CALL(TrunkPanel_SetCount, self, line, entry->count);

    table = (DeckTable *)self->table;
    entry = (CardEntry *)((SharedRef *)table->shown[DECK_ROW_TRUNK].first)[index].obj;
    int32_t limit = CALL(Card_GetLimit, entry->card);
    if (limit == 3) {
        self->limits[line].base.active = 0;
        return;
    }
    self->limits[line].base.active = 1;
    CALL(Label_SetCell, &self->limits[line], limit);
}
