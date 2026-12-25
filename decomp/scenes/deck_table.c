/* Cards of the deck editor, tidying */
#include "../types/card_tile.h"
#include "../types/deck_table.h"

/* erases every ref in the vector whose object reports it is no longer active, keeping the shared rings linked */
GAME_FN(0x462fe0, THISCALL, void, DeckTable_RemoveArrived, (Vector *refs)) {
    SharedRef *cur = (SharedRef *)refs->first;
    if (cur == (SharedRef *)refs->last) {
        return;
    }
    SharedRef *ahead = cur + 1;
    do {
        ScreenObject *obj = (ScreenObject *)cur->obj;
        if ((VCALL(obj, SCREEN_OBJECT_IS_ACTIVE) & 0xff) != 0) {
            cur++;
            ahead++;
            continue;
        }
        SharedRef *end = (SharedRef *)refs->last;
        if (ahead != end) {
            for (SharedRef *src = ahead; src != end; src++) {
                SharedRef *dest = src - 1;
                /* let go of the ref being overwritten, then take over src's place in its object's ring */
                VCALL(dest, 4);
                if (src->next) {
                    dest->next = src;
                    dest->prev = src->prev;
                    src->prev->next = dest;
                    src->prev = dest;
                }
                dest->obj = src->obj;
            }
        }
        /* the copy left over at the end is destroyed and the vector shrinks by one */
        SharedRef *spare = (SharedRef *)refs->last - 1;
        VCALL(spare, 0, 0);
        refs->last -= 0x10;
    } while (cur != (SharedRef *)refs->last);
}

/* clears the sort state of one deck row, except the trunk which gets its own reset */
GAME_FN(0x4633d0, THISCALL, void, DeckTable_ResetSort, (DeckTable *self, int32_t idx)) {
    if (idx == 3) {
        CALL(DeckTable_SortListSimple, self, 3, 1, 0, 0);
        return;
    }
    CALL(DeckTable_SortListSimple, self, idx, 7, 0, 0);
    CALL(DeckTable_SortListSimple, self, idx, 2, 0, 1);
    self->sort[idx] = 0;
}

/* Constructor of the deck editor: builds its child arrays and the eight count labels, loads the
 * background layout, and pads the badge vector to ten entries */
GAME_FN(0x463420, THISCALL, uint8_t *, DeckTable_Construct, (DeckTable *table)) {
    uint8_t *gframe = (uint8_t *)guest_frame();
    uint8_t *alloc_a = gframe + 0x12;
    uint8_t *alloc_b = gframe + 0x13;
    String *wallpaper = (String *)(gframe + 0x3c);
    String *directory = (String *)(gframe + 0x2c);
    uint32_t str_args[5] = {0, 0, 0, 0, 0};    /* a String built on the stack, passed by value */
    String *font_name = (String *)&str_args[1];
    Layout *layout;
    uint32_t wallpaper_text, directory_text;
    int k;

    CALL(Array_ConstructEach, table->rows, 0x10, 4, AT_Vector_Construct, AT_Vector_DestroyAll);
    table->trunk_card.vtbl = ADDR(TileRef_Vtable);
    table->trunk_card.obj = NULL;
    table->trunk_card.prev = NULL;
    table->trunk_card.next = NULL;

    CALL(Array_ConstructEach, table->all, 0x10, 4, AT_Vector_Construct, AT_Vector_DestroyAll);
    CALL(Array_ConstructEach, table->shown, 0x10, 4, AT_Vector_Construct, AT_Vector_DestroyAll);

    layout = &table->pictures;
    table->cursor_time = 0;
    CALL(ImageList_ConstructBase, layout);
    CALL(Vector_Construct, &layout->list.images);
    layout->list.vtbl = ADDR(ImageList_Vtable);
    layout->list.has_load_options = 0;
    layout->list.load_option_c = 0;
    layout->list.load_option_b = 0;
    layout->list.load_option_a = 0;
    CALL(Vector_ConstructWithAlloc, &layout->name, alloc_a);
    layout->list.vtbl = ADDR(Layout_Vtable);

    table->selected = -1;
    table->anim_state = 0;
    table->unknown_1bc = 0;
    FIELD(uint8_t, table, 0x209) = 0;
    CALL(Array_ConstructEach, table->counts, 0xd8, 8, AT_Label_Construct, AT_Label_Destruct);

    table->drag_row = -1;
    CALL(Array_ConstructEach, table->type_ahead, 0x1c, 4, AT_TypeAhead_Construct, AT_NamedEntry_Destruct);
    CALL(UndoRing_Construct, &table->undo);

    table->dialog.obj = NULL;
    table->dialog.vtbl = ADDR(PanelRef_Vtable);
    table->dialog.prev = NULL;
    table->dialog.next = NULL;
    table->side_counter.obj = NULL;
    table->side_counter.vtbl = ADDR(SideBalanceRef_Vtable);
    table->side_counter.prev = NULL;
    table->side_counter.next = NULL;
    table->badges.first = NULL;
    table->badges.alloc = *alloc_a;
    table->badges.last = NULL;
    table->badges.end = NULL;
    CALL(SelectBox_Construct, &table->select_box);

    table->flying.first = NULL;
    table->flying.alloc = *alloc_a;
    table->flying.last = NULL;
    table->flying.end = NULL;
    table->show_details = 0;
    table->vtbl = ADDR(DeckTable_Vtable);
    DeckTable_Current = table;
    DeckTable_SelectedTile = 0;
    table->held = 0;
    table->holding = 0;
    table->source_row = -1;
    table->source = -1;

    for (k = 0; k < 4; k++) {
        uint32_t *block = (uint32_t *)&table->unknown_1c0[16 * k];
        block[0] = 0;
        block[1] = 0;
        block[2] = 0;
        block[3] = 0;
        table->unknown_f0[k] = -1;
        table->sort[k] = 0;
    }

    wallpaper_text = CALL(String_Construct, wallpaper, STR(0x5ec3d8, "deck_c/kabegami.txt"), alloc_a);
    directory_text = CALL(String_Construct, directory, STR(0x5eb5e0, "Mege/y/"), alloc_b);
    CALL(String_Concat, &str_args[1], directory_text, wallpaper_text);
    VCALL(layout, 0, str_args[1], str_args[2], str_args[3], str_args[4]);
    CALL(String_Tidy, directory, 1);
    CALL(String_Tidy, wallpaper, 1);

    str_args[3] = 0x4636d1;
    str_args[4] = 1;

    for (k = 0; k < 8; k++)
        table->totals[k] = 0;

    {
        uint32_t *pos = (uint32_t *)ADDR(DeckTable_CountPositions);
        uint32_t *total = (uint32_t *)table->totals;
        Label *label = table->counts;

        do {
            uint32_t len, i, x, y, value;
            const uint8_t *font = (const uint8_t *)STR(0x5ec3c8, "deck_c/font.txt");

            font_name->alloc = *alloc_b;
            CALL(String_Tidy, font_name, 0);

            len = 0;
            while (font[len] != 0) len++;

            if ((CALL(String_Reserve, font_name, len, 1) & 0xff) != 0) {
                uint8_t *dst = (uint8_t *)font_name->text;
                for (i = 0; i < len; i++)
                    dst[i] = font[i];
                font_name->length = len;
                font_name->text[len] = 0;
            }

            CALL(Label_LoadLayout, label, str_args[1], str_args[2], str_args[3], str_args[4]);

            x = pos[0];
            y = pos[1];
            label->x = x;
            label->y = y;
            CALL(Label_SetPicture, label, 0, 9);

            value = total[0];
            str_args[4] = value;
            CALL(String_Construct, &str_args[0], STR(0x5ec3c0, "%02d"), alloc_b);
            CALL(Label_SetNumber, label, str_args[0], str_args[1], str_args[2], str_args[3], str_args[4]);

            pos += 2;
            total += 1;
            label += 1;
        } while ((int32_t)(uint32_t)pos < (int32_t)ADDR(SortPanel_ButtonPositions));
    }

    /* the directory string's stack space is reused as the temporary badge reference */
    {
        SharedRef *badge = (SharedRef *)directory;
        SharedRef *next;

        badge->obj = NULL;
        badge->vtbl = ADDR(BadgeRef_Vtable);
        badge->prev = NULL;
        badge->next = NULL;

        {
            Vector *badges = &table->badges;
            uint8_t *first = badges->first;
            uint32_t count = 0;
            int insert = 0;

            if (!first) {
                count = 0;
                insert = 1;
            } else {
                uint8_t *last = badges->last;
                uint32_t size = (uint32_t)((int32_t)(last - first) >> 4);
                if (size < 10) {
                    count = size;
                    insert = 1;
                } else if (size > 10) {
                    uint32_t new_last = CALL(Vector_AssignRefs, last, last, first + 0xa0);
                    uint8_t *old_last = badges->last;
                    CALL(Vector_DestroyRefs, new_last, old_last);
                    badges->last = (uint8_t *)new_last;
                }
            }

            if (insert)
                CALL(Vector_InsertBadgeRefs, badges, badges->last, 10 - count, badge);
        }

        next = badge->next;
        badge->vtbl = ADDR(BadgeRef_Vtable);
        if (next) {
            if (next == badge) {
                void *obj = badge->obj;
                if (obj) VCALL(obj, 0, 1);
            } else {
                next->prev = badge->prev;
                badge->prev->next = next;
            }
        }
    }

    FIELD(uint32_t, &table->select_box, 0x160) = 0;
    FIELD(uint32_t, &table->select_box, 0x15c) = 0;
    table->cursor[0] = 0;
    table->cursor[1] = 0;
    table->cursor[2] = 0;
    table->cursor[3] = 0;
    table->cursor[4] = 0;
    table->cursor_row = 0;
    table->cursor_area = 0;
    table->key_repeat = 0;
    return (uint8_t *)table;
}

static SharedRef *TileRefs(DeckTable *self, int32_t row) {
    return (SharedRef *)self->rows[row].first;
}

/* adds a new tile showing the card to the end of rows[*row] and returns it */
GAME_FN(0x464930, THISCALL, uint32_t, DeckTable_AddTile,
        (DeckTable *self, uint32_t card, int32_t *row, uint32_t amount)) {
    Vector *cards = &self->rows[*row];
    int32_t count = cards->first == 0 ? 0 : (int32_t)(cards->last - cards->first) >> 4;

    CardTile *tile = (CardTile *)CALL(Mem_Alloc, sizeof(CardTile));
    if (tile) {
        CALL(ScreenObject_Construct, &tile->base, 1);
        CALL(CardArt_ConstructBase, &tile->sprite);
        tile->sprite.card = 0xffffffff;     /* no picture yet */
        tile->to_x = 0;
        tile->from_x = 0;
        uint16_t face_wanted = tile->face_wanted;
        tile->to_y = 0;
        tile->from_y = 0;
        uint16_t face = tile->face;
        face_wanted = (face_wanted & 0x3fc0) | 0x8014;
        face = (face & 0x3ffe) | 0x8000;
        tile->remove = 0;
        tile->base.vtbl = ADDR(CardTile_Vtable);
        tile->x = 0;
        tile->y = 0;
        tile->scale = 0x10000;
        tile->angle = 0;
        tile->time = 0;
        tile->moving = 0;
        tile->spiral_at_turn = -1;
        tile->face_wanted = face_wanted;
        tile->face = face;
        tile->base.layer = 0;
        DeckTable_ShowPointed = 1;
        tile->turn = 0x100;                 /* face up */
        tile->unknown_1d = 0;
        tile->copies = 0;
        tile->unknown_1e = 0;
        tile->motion = TILE_GLIDE;
        tile->picked = 0;
        tile->next_card = 0;
        DeckTable_SelectedTile = 0;
        tile->card = card;
        tile->sprite.card = card;
    }

    cards = &self->rows[*row];
    SharedRef ref;
    CALL(SharedRef_ConstructTile, &ref, 0, 0);
    VCALL(&ref, 4);
    if (tile) {
        ref.obj = tile;
        ref.prev = &ref;
        ref.next = &ref;
    }
    CALL(Vector_InsertTileRef, cards, cards->last, &ref);
    CALL(SharedRef_DestructTile, &ref);

    CardTile *added = (CardTile *)TileRefs(self, *row)[count].obj;
    added->row = *row;
    CALL(DeckTable_ChangeCount, self, card, *row, amount);
    self->sort[*row] = 0;
    return (uint32_t)TileRefs(self, *row)[count].obj;
}

/* takes a tile out of a row: counts its card down, moves the later ones up and drops the last slot */
GAME_FN(0x464be0, THISCALL, uint32_t, DeckTable_RemoveTile, (DeckTable *self, SharedRef *tile, int32_t row)) {
    uint32_t card = ((CardTile *)tile->obj)->card;
    CALL(DeckTable_ChangeCount, self, card, row, -1);

    Vector *refs = (Vector *)((uint32_t)(row + 2) * sizeof(Vector) + (uint32_t)self);    /* &self->rows[row] */
    uint32_t end = (uint32_t)refs->last;
    if ((uint32_t)tile + sizeof(SharedRef) != end) {
        SharedRef *to = tile;
        do {
            /* to[0] = to[1], as SharedRef assigns */
            SharedRef *from = to + 1;
            VCALL(to, 4);
            if (from->next) {
                to->next = from;
                to->prev = from->prev;
                from->prev->next = to;
                from->prev = to;
            }
            to->obj = from->obj;
            to++;
        } while ((uint32_t)(to + 1) != end);
    }

    uint32_t last = (uint32_t)refs->last - sizeof(SharedRef);
    VCALL(last, 0, 0);
    refs->last -= sizeof(SharedRef);
    return (uint32_t)refs->last;
}
