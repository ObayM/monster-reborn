#include "../types/deck_table.h"
#include "../pictures.h"

/* one tile of a deck row, only the fields this function touches */
typedef struct RowTile {
    uint8_t unknown_00[0x04];
    uint8_t visible;            /* 0x04 */
    uint8_t unknown_05[0x07];
    uint32_t unknown_0c;        /* 0x0c set to 2004 */
    uint8_t unknown_10[0x04];
    uint32_t art;               /* 0x14  number in the mini card picture list */
    uint8_t unknown_18[0x08];
    uint32_t unknown_20;        /* 0x20 cleared */
    uint8_t unknown_24[0x30];
    int32_t x;                  /* 0x54  three positions, all set to the tile's place */
    int32_t y;                  /* 0x58 */
    int32_t x2;                 /* 0x5c */
    int32_t y2;                 /* 0x60 */
    int32_t x3;                 /* 0x64 */
    int32_t y3;                 /* 0x68 */
    uint8_t unknown_6c[0x08];
    int32_t unknown_74;         /* 0x74 */
    uint8_t unknown_78[0x08];
    uint32_t unknown_80;        /* 0x80 set to 0x100 */
    uint8_t flag_84;            /* 0x84 set to 1 */
} RowTile;
_Static_assert(offsetof(RowTile, visible) == 0x04, "RowTile.visible");
_Static_assert(offsetof(RowTile, unknown_0c) == 0x0c, "RowTile.unknown_0c");
_Static_assert(offsetof(RowTile, art) == 0x14, "RowTile.art");
_Static_assert(offsetof(RowTile, x) == 0x54, "RowTile.x");
_Static_assert(offsetof(RowTile, y3) == 0x68, "RowTile.y3");
_Static_assert(offsetof(RowTile, unknown_74) == 0x74, "RowTile.unknown_74");
_Static_assert(offsetof(RowTile, unknown_80) == 0x80, "RowTile.unknown_80");
_Static_assert(offsetof(RowTile, flag_84) == 0x84, "RowTile.flag_84");

/* message 3 lays the trunk row's tiles out in one column, any other message goes to DeckTable_ArrangeRow */
GAME_FN(0x4667c0, THISCALL, void, DeckTable_LayoutRow, (DeckTable *self, int32_t msg)) {
    int32_t height, width;
    int32_t count, y, offset, limit;
    Vector *row;

    if (msg != 3) {
        CALL(DeckTable_ArrangeRow, self, msg, 0, 0);
        return;
    }
    row = &self->rows[DECK_ROW_TRUNK];
    if (row->first == NULL) return;
    if ((((uint32_t)(uintptr_t)row->last - (uint32_t)(uintptr_t)row->first) & 0xfffffff0u) == 0) return;

    {
        RowTile *first_tile = ((SharedRef *)row->first)->obj;
        uint32_t art;
        uint32_t picture;
        if (first_tile->unknown_74 > 0x7f)
            art = first_tile->art;
        else
            art = 0;
        picture = CALL(ImageList_Get, CardArt_MiniList, art);
        VCALL(picture, SURFACE_GET_SIZE, &width, &height);
    }

    count = 0;
    offset = 0;
    y = 0;
    for (;;) {
        uint8_t *first = row->first;
        if (first != NULL && (int32_t)(((uint32_t)(uintptr_t)row->last - (uint32_t)(uintptr_t)first) & 0xfffffff0u) >= 0xa0) {
            limit = 10;
        } else if (first == NULL) {
            limit = 0;
        } else {
            limit = (int32_t)((uint32_t)(uintptr_t)row->last - (uint32_t)(uintptr_t)first) >> 4;
        }
        if (count >= limit) break;

        if (y < 550) {
            RowTile *tile = ((SharedRef *)(row->first + offset))->obj;
            tile->visible = 1;
        }
        {
            RowTile *tile = ((SharedRef *)(row->first + offset))->obj;
            int32_t ny = height / 2 + y + DeckTable_OriginY;
            int32_t nx;
            y += 55;
            nx = width / 2 + DeckTable_ListOriginX;
            tile->unknown_20 = 0;
            tile->flag_84 = 1;
            tile->x2 = nx;
            tile->x = nx;
            tile->x3 = nx;
            tile->y2 = ny;
            tile->y = ny;
            tile->y3 = ny;
            tile->unknown_80 = 0x100;
        }
        {
            RowTile *tile = ((SharedRef *)(row->first + offset))->obj;
            count++;
            offset += 0x10;
            tile->unknown_0c = 0x7d4;
        }
    }
}
