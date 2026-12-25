#include "../types/card_tile.h"
#include "../types/deck_table.h"
#include "../types/trunk_panel.h"

/* the trunk row at the top of the panel's list, from the scroll bar's hit test */
static uint32_t Scroll_HitTest(TrunkPanel *panel)
{
    uint32_t vtbl = *(uint32_t *)&panel->scroll;
    uint32_t fn = *(uint32_t *)(vtbl + 0x2c);
    return CALL_THIS(fn, &panel->scroll);
}

/* refreshes the active-slot globals from the current index and the container's capacity */
GAME_FN(0x46ccb0, THISCALL, void, TrunkPanel_UpdatePointedCard, (TrunkPanel *panel))
{
    DeckTable *table;
    int32_t selected;
    int32_t first_row;
    int32_t visible_count;
    int32_t index;
    uint32_t offset;
    SharedRef *entries;
    uint32_t tile;

    table = (DeckTable *)(uintptr_t)panel->table;
    selected = table->selected;
    first_row = (int32_t)Scroll_HitTest(panel);
    if (selected >= first_row) {
        table = (DeckTable *)(uintptr_t)panel->table;
        if (table->shown[DECK_ROW_TRUNK].first != 0 &&
            (int32_t)((table->shown[DECK_ROW_TRUNK].last - table->shown[DECK_ROW_TRUNK].first) & 0xfffffff0u) > 0xa0) {
            visible_count = 10;
        } else if (table->shown[DECK_ROW_TRUNK].first == 0) {
            visible_count = 0;
        } else {
            visible_count = (int32_t)(table->shown[DECK_ROW_TRUNK].last - table->shown[DECK_ROW_TRUNK].first) >> 4;
        }

        index = table->selected;
        first_row = (int32_t)Scroll_HitTest(panel);
        if (index < (int32_t)((uint32_t)first_row + (uint32_t)visible_count)) {
            table = (DeckTable *)(uintptr_t)panel->table;
            index = table->selected;
            first_row = (int32_t)Scroll_HitTest(panel);
            index = index - first_row;
            entries = (SharedRef *)table->rows[DECK_ROW_TRUNK].first;
            offset = (uint32_t)index << 4;
            tile = FIELD(uint32_t, entries, offset + 4);    /* entries[index].obj, the CardTile */
            DeckTable_ShowPointed = 1;
            DeckTable_PointedTile = (CardTile *)tile;

            table = (DeckTable *)(uintptr_t)panel->table;
            if (table->held != 0) {
                index = table->selected;
                first_row = (int32_t)Scroll_HitTest(panel);
                index = index - first_row;
                entries = (SharedRef *)table->rows[DECK_ROW_TRUNK].first;
                offset = (uint32_t)index << 4;
                tile = FIELD(uint32_t, entries, offset + 4);
                DeckTable_SelectedTile = tile;
            }
            return;
        }
    }

    table = (DeckTable *)(uintptr_t)panel->table;
    if (table->rows[DECK_ROW_TRUNK].first != 0 &&
        ((table->rows[DECK_ROW_TRUNK].last - table->rows[DECK_ROW_TRUNK].first) & 0xfffffff0u) != 0) {
        DeckTable_PointedTile = NULL;
        DeckTable_SelectedTile = 0;
    }
}
