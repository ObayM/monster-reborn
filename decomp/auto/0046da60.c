#include "../types/card_tile.h"
#include "../types/deck_table.h"
#include "../pictures.h"
#include "../types/trunk_panel.h"

/* how many trunk cards there are to show, never more than the 10 visible rows */
static int32_t RowCount(DeckTable *table) {
    Vector *cards = &table->shown[DECK_ROW_TRUNK];
    if (cards->first && (int32_t)((cards->last - cards->first) & ~15) > 0xa0)
        return 10;
    if (!cards->first)
        return 0;
    return (int32_t)(cards->last - cards->first) >> 4;
}

static uint32_t RowCard(DeckTable *table, int32_t row) {
    SharedRef *tiles = (SharedRef *)table->rows[DECK_ROW_TRUNK].first;
    return ((CardTile *)tiles[row].obj)->card;
}

/* draws the trunk list's rows: mode 0 the full rows with a monster's pictures, mode 1 only two of the labels */
GAME_FN(0x46da60, THISCALL, void, TrunkPanel_DrawRows, (TrunkPanel *self, uint8_t *dev, int32_t mode)) {
    struct rect clip = { 0, 0, TrunkPanel_ListOriginX + 0xb5, 600 };

    if (mode == 0) {
        for (int32_t i = 0; RowCount((DeckTable *)self->table) > i; i++) {
            int32_t y = i * 0x37;
            uint32_t card = RowCard((DeckTable *)self->table, i);
            uint32_t name_x = TrunkPanel_ListOriginX + 0x2b;
            uint32_t name_y = y + TrunkPanel_ListOriginY + 9;
            VCALL(dev, 0x4c, self->names[i], name_x, name_y, 0, 0, &clip);
            if ((uint16_t)CALL(Card_Frame, card) < 7) {
                Label *attack = &self->columns[0][i];
                Label *defense = &self->columns[1][i];
                attack->x = TrunkPanel_ListOriginX + 0x2a;
                attack->y = y + TrunkPanel_ListOriginY + 0x1c;
                defense->x = TrunkPanel_ListOriginX + 0x48;
                defense->y = y + TrunkPanel_ListOriginY + 0x1c;
                VCALL(attack, LABEL_DRAW, dev);
                VCALL(defense, LABEL_DRAW, dev);
                uint32_t slash = CALL(ImageList_Get, &self->pictures.list, 4);
                uint32_t slash_x = TrunkPanel_ListOriginX + 0x42;
                uint32_t slash_y = y + TrunkPanel_ListOriginY + 0x1c;
                VCALL(dev, SURFACE_COPY_KEYED, slash, slash_x, slash_y, 0, 0, 0);
                VCALL(&self->columns[4][i], LABEL_DRAW, dev);
                int index = 5;
                uint32_t icon = picture(&self->pictures, &index);
                uint32_t icon_x = TrunkPanel_ListOriginX + 0x8e;
                uint32_t icon_y = y + TrunkPanel_ListOriginY + 0x1b;
                VCALL(dev, SURFACE_COPY_KEYED, icon, icon_x, icon_y, 0, 0, 0);
            }
            VCALL(&self->columns[2][i], LABEL_DRAW, dev);
            if (self->columns[3][i].unknown_ac)
                VCALL(&self->columns[3][i], LABEL_DRAW, dev);
        }
    } else if (mode == 1) {
        for (int32_t i = 0; RowCount((DeckTable *)self->table) > i; i++) {
            if ((uint16_t)CALL(Card_Frame, RowCard((DeckTable *)self->table, i)) < 7) {
                Label *attack = &self->columns[0][i];
                Label *defense = &self->columns[1][i];
                attack->x = TrunkPanel_ListOriginX + 0x2d;
                attack->y = i * 0x37 + TrunkPanel_ListOriginY + 0xc;
                defense->x = TrunkPanel_ListOriginX + 0x2d;
                defense->y = i * 0x37 + TrunkPanel_ListOriginY + 0x1c;
                VCALL(attack, LABEL_DRAW, dev);
                VCALL(defense, LABEL_DRAW, dev);
            }
        }
    }
}
