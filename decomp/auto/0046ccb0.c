#include "../types/card_tile.h"
#include "../types/deck_table.h"
#include "../types/trunk_panel.h"

/* the trunk row at the top of the panel's list, from the scroll bar's hit test */
static uint32_t Scroll_HitTest(TrunkPanel *panel)
{
    return VCALL(&panel->scroll, CONTROL_HIT_TEST);
}

/* refreshes the pointed-card globals from the selected entry and what the list shows */
GAME_FN(0x46ccb0, THISCALL, void, TrunkPanel_UpdatePointedCard, (TrunkPanel *panel))
{
    DeckTable *table = (DeckTable *)(uintptr_t)panel->table;
    int32_t selected = table->selected;
    int32_t first_row = (int32_t)Scroll_HitTest(panel);
    if (selected >= first_row) {
        table = (DeckTable *)(uintptr_t)panel->table;
        Vector *shown = &table->shown[DECK_ROW_TRUNK];
        int32_t visible_count;
        if (shown->first != 0 && (int32_t)((shown->last - shown->first) & 0xfffffff0u) > 0xa0) {
            visible_count = 10;
        } else if (shown->first == 0) {
            visible_count = 0;
        } else {
            visible_count = (int32_t)(shown->last - shown->first) >> 4;
        }

        selected = table->selected;
        first_row = (int32_t)Scroll_HitTest(panel);
        if (selected < (int32_t)((uint32_t)first_row + (uint32_t)visible_count)) {
            table = (DeckTable *)(uintptr_t)panel->table;
            int32_t row = table->selected;
            first_row = (int32_t)Scroll_HitTest(panel);
            row -= first_row;
            SharedRef *entries = (SharedRef *)table->rows[DECK_ROW_TRUNK].first;
            CardTile *tile = entries[row].obj;
            DeckTable_ShowPointed = 1;
            DeckTable_PointedTile = tile;

            table = (DeckTable *)(uintptr_t)panel->table;
            if (table->held != 0) {
                row = table->selected;
                first_row = (int32_t)Scroll_HitTest(panel);
                row -= first_row;
                entries = (SharedRef *)table->rows[DECK_ROW_TRUNK].first;
                DeckTable_SelectedTile = (uint32_t)(uintptr_t)entries[row].obj;
            }
            return;
        }
    }

    table = (DeckTable *)(uintptr_t)panel->table;
    Vector *rows = &table->rows[DECK_ROW_TRUNK];
    if (rows->first != 0 && ((rows->last - rows->first) & 0xfffffff0u) != 0) {
        DeckTable_PointedTile = NULL;
        DeckTable_SelectedTile = 0;
    }
}
