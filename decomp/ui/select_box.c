/* Rubber band card selection */
#include "../types/card_tile.h"
#include "../types/dash_rect.h"
#include "../types/deck_table.h"

/* destructor, the only thing to take down is the dashed rectangle */
GAME_FN(0x463c00, THISCALL, uint32_t, SelectBox_Destruct, (SelectBox *self)) {
    DashRect *rect = (DashRect *)self->outline;
    CALL(Surface_Destruct, &rect->surface);

    Layout *pictures = &rect->pictures;
    char *text = pictures->name.text;
    if (text) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = count - 1;
    }
    String_Reset(&pictures->name);

    pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);

    uint32_t *images = (uint32_t *)&pictures->list.images;
    uint32_t first = images[1];
    CALL(OwnVec_DestroyRange, first, images[2]);
    images[2] = first;
    CALL(Mem_Free, images[1]);
    images[1] = 0;
    images[2] = 0;
    images[3] = 0;

    CALL(AssetList_Destruct, pictures);
    return CALL(ScreenObject_Destruct, rect);
}

/* constructor: initializes the subobject at this+4, then the base at this; returns this */
GAME_FN(0x46a8e0, THISCALL, uint32_t, SelectBox_Construct, (uint32_t self)) {
    CALL(DashRect_Construct, self + 4);
    CALL(SelectBox_Reset, self);
    return self;
}

/* destructor */
GAME_FN(0x46a930, THISCALL, uint32_t, DashRect_Destruct, (DashRect *self)) {
    CALL(Surface_Destruct, &self->surface);

    Layout *pictures = &self->pictures;
    char *text = pictures->name.text;
    if (text) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0 || count == 0xff)
            CALL(Mem_Free, users);
        else
            *users = count - 1;
    }
    String_Reset(&pictures->name);

    pictures->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), pictures, 0x7fffffff);

    uint32_t *images = (uint32_t *)&pictures->list.images;
    uint32_t first = images[1];
    uint32_t last = images[2];
    for (uint32_t image = first; image != last; image += sizeof(OwnedPtr))
        CALL(OwnedPtr_Delete, image, 0);
    images[2] = first;
    /* first is still the same, so this never runs; it is what the inlined clear left behind */
    for (uint32_t image = images[1]; image != first; image += sizeof(OwnedPtr))
        CALL(OwnedPtr_Delete, image, 0);
    CALL(Mem_Free, images[1]);
    images[1] = 0;
    images[2] = 0;
    images[3] = 0;

    CALL(AssetList_Destruct, pictures);
    return CALL(ScreenObject_Destruct, self);
}

/* clears the state and the press position of the selection box */
GAME_FN(0x46aa60, THISCALL, void, SelectBox_Reset, (char *self)) {
    SelectBox *box = (SelectBox *)self;
    box->state = 0;
    box->press_y = 0;
    box->press_x = 0;
    FIELD(uint32_t, box, 0x158) = 0;
}

/* drags the selection rectangle: keeps the pointer inside the rows, marks the tiles it touches and steps the state */
GAME_FN(0x46aa80, THISCALL, uint32_t, SelectBox_Update, (SelectBox *self)) {
    int32_t x = 0, y = 0;
    Vector copy;

    uint8_t key_held = (uint8_t)CALL(Keys_IsHeld, Keys_Object, 0x16);
    VCALL(Mouse_Object, 4, &x, &y);  /* the mouse's current position */

    DashRect *box = (DashRect *)self->outline;
    if (box->base.active != 0) {
        int32_t right_edge = TrunkPanel_SlideX + 0x2a7;
        int32_t left_edge = DeckTable_RowRects[0] - 0x2d;
        int32_t capped = (x < right_edge) ? x : right_edge;
        if (left_edge > capped) {
            x = left_edge;
        } else if (x >= right_edge) {
            x = right_edge;
        }
        if (y < 599) {
            if (y < 0)
                y = 0;
        } else {
            y = 599;
        }
        CALL(DashRect_SetRect, box, self->press_x, self->press_y, x, y, 9999);

        DeckTable *table = DeckTable_Current;
        int32_t row_number = FIELD(int32_t, table, 0xbdc);
        int32_t art_width = 0, art_height = 0;
        int32_t per_row;

        uint32_t art = CALL(ImageList_Get, CardArt_MiniList, 0);
        VCALL(art, SURFACE_GET_SIZE, &art_width, &art_height);
        int32_t index = 0;
        int32_t half_width = art_width / 2;
        int32_t half_height = art_height / 2;

        if (row_number == 0) {
            per_row = self->unknown_158;
        } else {
            Vector *row = &table->rows[row_number];
            if (row->first == NULL)
                per_row = 0;
            else
                per_row = (int32_t)(row->last - row->first) >> 4;
        }
        CALL(Vector_ConstructTileCopy, &copy, &table->rows[row_number]);

        uint32_t first = (uint32_t)copy.first;
        uint32_t last = (uint32_t)copy.last;
        int32_t column = 0;
        if (first != last) {
            SharedRef *ref = (SharedRef *)first;
            do {
                CardTile *tile = ref->obj;
                int32_t tile_x = tile->x;
                int32_t tile_y = tile->y;
                int32_t count, next_dx;
                int wraps = 0;

                if (first == 0)
                    count = 0;
                else
                    count = ((int32_t)(last - first)) >> 4;

                if (index == count - 1) {
                    wraps = 1;
                } else if (row_number != DECK_ROW_TRUNK) {
                    column++;
                    if (column == per_row)
                            wraps = 1;
                }
                if (wraps) {
                    column = 0;
                    next_dx = half_width * 2;
                } else {
                    next_dx = ((CardTile *)ref[1].obj)->x - tile_x;
                }

                if (key_held == 0) {
                    tile->picked = 0;
                }

                if (tile_x - half_width <= box->right &&
                    next_dx - half_width + tile_x > box->left &&
                    tile_y - half_height <= box->bottom &&
                    half_height + tile_y > box->top &&
                    FIELD(int32_t, DeckTable_Current, 0xbdc) == row_number) {
                    ((CardTile *)ref->obj)->picked = 1;
                }
                index++;
                ref++;
            } while ((uint32_t)ref != last);
        }

        for (uint32_t ref = first; ref != last; ref += sizeof(SharedRef))
            VCALL(ref, 0, 0);  /* let go of the copy's references */
        CALL(Mem_Free, copy.first);
    }

    switch (self->state) {
    case 1:
        if (x > DeckTable_RowRects[0] - 0x2d && x < TrunkPanel_SlideX + 0x2a7) {
            box->base.active = 1;
            self->press_y = y;
            self->press_x = x;
            CALL(DashRect_SetRect, box, x, y, x, y, 9999);
            self->state = 2;
            DeckTable_Current->unknown_1bc = 1;
            return 0;
        }
        self->state = 0;
        break;
    case 3:
        box->base.active = 0;
        self->state = (CALL(DeckTable_CountPicked, DeckTable_Current) != 0) ? 4 : 0;
        DeckTable_Current->unknown_1bc = 10;
        break;
    }
    return 0;
}
