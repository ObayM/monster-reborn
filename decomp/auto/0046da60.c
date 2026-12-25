#include "../pictures.h"
#include "../types/trunk_panel.h"

/* how many of the deck table's 16-byte entries there are to show, never more than the 10 visible rows */
static int32_t TrunkPanel_RowCount(uint8_t *table) {
    uint32_t first = FIELD(uint32_t, table, 0xe4);
    uint32_t last = FIELD(uint32_t, table, 0xe8);
    if (first != 0 && (int32_t)((last - first) & 0xfffffff0u) > 0xa0)
        return 10;
    if (first == 0)
        return 0;
    return (int32_t)(last - first) >> 4;
}

/* draws the trunk list's rows: mode 0 the full rows with a monster's pictures, mode 1 only two of the labels */
GAME_FN(0x46da60, THISCALL, void, TrunkPanel_DrawRows, (TrunkPanel *self, uint8_t *dev, int32_t mode)) {
    uint32_t clip[4] = {0, 0, GAME_VAR(uint32_t, ADDR(TrunkPanel_ListOriginX)) + 0xb5, 600};

    if (mode == 0) {
        for (int32_t i = 0;; i++) {
            uint8_t *table = (uint8_t *)self->table;
            if (TrunkPanel_RowCount(table) <= i)
                break;
            int32_t y = i * 0x37;
            uint8_t *card = FIELD(uint8_t *, FIELD(uint8_t *, table, 0x54), i * 0x10 + 4);
            uint32_t id = FIELD(uint32_t, card, 0x50);
            uint32_t name_x = GAME_VAR(uint32_t, ADDR(TrunkPanel_ListOriginX)) + 0x2b;
            uint32_t name_y = y + GAME_VAR(uint32_t, ADDR(TrunkPanel_ListOriginY)) + 9;
            VCALL(dev, 0x4c, self->names[i], name_x, name_y, 0, 0, clip);
            if ((uint16_t)CALL(Card_Frame, id) < 7) {
                Label *col0 = &self->columns[0][i];
                Label *col1 = &self->columns[1][i];
                col0->x = GAME_VAR(uint32_t, ADDR(TrunkPanel_ListOriginX)) + 0x2a;
                col0->y = y + GAME_VAR(uint32_t, ADDR(TrunkPanel_ListOriginY)) + 0x1c;
                col1->x = GAME_VAR(uint32_t, ADDR(TrunkPanel_ListOriginX)) + 0x48;
                col1->y = y + GAME_VAR(uint32_t, ADDR(TrunkPanel_ListOriginY)) + 0x1c;
                VCALL(col0, LABEL_DRAW, dev);
                VCALL(col1, LABEL_DRAW, dev);
                uint32_t picture = CALL(ImageList_Get, &self->pictures, 4);
                uint32_t picture_x = GAME_VAR(uint32_t, ADDR(TrunkPanel_ListOriginX)) + 0x42;
                uint32_t picture_y = y + GAME_VAR(uint32_t, ADDR(TrunkPanel_ListOriginY)) + 0x1c;
                VCALL(dev, 0x08, picture, picture_x, picture_y, 0, 0, 0);
                VCALL(&self->columns[4][i], LABEL_DRAW, dev);
                uint32_t index = 5;
                void *shared = self->pictures.list.ref.obj;
                VCALL(shared, 0x00, &index);
                VCALL(&self->pictures, 0x08, index, 0xffffffff);
                FIELD(uint32_t *, &self->pictures, 0x28)[index] = 0;
                uint32_t icon_x = GAME_VAR(uint32_t, ADDR(TrunkPanel_ListOriginX)) + 0x8e;
                uint32_t icon_y = y + GAME_VAR(uint32_t, ADDR(TrunkPanel_ListOriginY)) + 0x1b;
                OwnedPtr *images = (OwnedPtr *)self->pictures.list.images.first;
                VCALL(dev, 0x08, images[index].ptr, icon_x, icon_y, 0, 0, 0);
            }
            VCALL(&self->columns[2][i], LABEL_DRAW, dev);
            if (self->columns[3][i].unknown_ac != 0)
                VCALL(&self->columns[3][i], LABEL_DRAW, dev);
        }
    } else if (mode == 1) {
        for (int32_t i = 0;; i++) {
            uint8_t *table = (uint8_t *)self->table;
            if (TrunkPanel_RowCount(table) <= i)
                break;
            uint8_t *card = FIELD(uint8_t *, FIELD(uint8_t *, table, 0x54), i * 0x10 + 4);
            if ((uint16_t)CALL(Card_Frame, FIELD(uint32_t, card, 0x50)) < 7) {
                Label *col0 = &self->columns[0][i];
                Label *col1 = &self->columns[1][i];
                col0->x = GAME_VAR(uint32_t, ADDR(TrunkPanel_ListOriginX)) + 0x2d;
                col0->y = i * 0x37 + GAME_VAR(uint32_t, ADDR(TrunkPanel_ListOriginY)) + 0xc;
                col1->x = GAME_VAR(uint32_t, ADDR(TrunkPanel_ListOriginX)) + 0x2d;
                col1->y = i * 0x37 + GAME_VAR(uint32_t, ADDR(TrunkPanel_ListOriginY)) + 0x1c;
                VCALL(col0, LABEL_DRAW, dev);
                VCALL(col1, LABEL_DRAW, dev);
            }
        }
    }
}
