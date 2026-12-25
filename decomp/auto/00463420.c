#include "../types/deck_table.h"

/* Constructor of the deck editor: builds its child arrays and the eight count labels, loads the
 * background layout, and pads the badge vector to ten entries */
GAME_FN(0x463420, THISCALL, uint8_t *, DeckTable_Construct, (DeckTable *table)) {
    uint8_t *gframe = (uint8_t *)guest_frame();
    uint8_t *alloc_a = gframe + 0x12;
    uint8_t *alloc_b = gframe + 0x13;
    String *wallpaper = (String *)(gframe + 0x3c);
    String *directory = (String *)(gframe + 0x2c);
    uint32_t str_args[5] = {0, 0, 0, 0, 0};    /* a String built on the stack, passed by value */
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
        FIELD(uint32_t, table, 0x1c0 + 16 * k) = 0;
        FIELD(uint32_t, table, 0x1c4 + 16 * k) = 0;
        FIELD(uint32_t, table, 0x1c8 + 16 * k) = 0;
        FIELD(uint32_t, table, 0x1cc + 16 * k) = 0;
        table->unknown_f0[k] = -1;
        table->sort[k] = 0;
    }

    wallpaper_text = CALL(String_Construct, wallpaper, STR(0x5ec3d8, "deck_c/kabegami.txt"), alloc_a);
    directory_text = CALL(String_Construct, directory, STR(0x5eb5e0, "Mege/y/"), alloc_b);
    CALL(String_Concat, &str_args[1], directory_text, wallpaper_text);
    CALL_THIS(*(uint32_t *)(uintptr_t)layout->list.vtbl, layout, str_args[1], str_args[2], str_args[3], str_args[4]);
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

            ((uint8_t *)&str_args[1])[0] = *alloc_b;
            CALL(String_Tidy, &str_args[1], 0);

            len = 0;
            while (font[len] != 0) len++;

            if ((CALL(String_Reserve, &str_args[1], len, 1) & 0xff) != 0) {
                uint8_t *dst = (uint8_t *)str_args[2];
                for (i = 0; i < len; i++)
                    dst[i] = font[i];
                str_args[3] = len;
                ((uint8_t *)str_args[2])[len] = 0;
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
        uint8_t *badge = (uint8_t *)directory;
        uint32_t next, obj, vtable, fn;

        FIELD(uint32_t, badge, 4) = 0;
        FIELD(uint32_t, badge, 0) = ADDR(BadgeRef_Vtable);
        FIELD(uint32_t, badge, 0xc) = 0;
        FIELD(uint32_t, badge, 8) = 0;

        {
            uint8_t *badges = (uint8_t *)&table->badges;
            uint32_t first = FIELD(uint32_t, badges, 4);
            uint32_t count = 0;
            int insert = 0;

            if (first == 0) {
                count = 0;
                insert = 1;
            } else {
                uint32_t last = FIELD(uint32_t, badges, 8);
                uint32_t size = (uint32_t)((int32_t)(last - first) >> 4);
                if (size < 10) {
                    count = size;
                    insert = 1;
                } else if (size > 10) {
                    uint32_t new_last = CALL(Vector_AssignRefs, last, last, first + 0xa0);
                    uint32_t old_last = FIELD(uint32_t, badges, 8);
                    CALL(Vector_DestroyRefs, new_last, old_last);
                    FIELD(uint32_t, badges, 8) = new_last;
                }
            }

            if (insert)
                CALL(Vector_InsertBadgeRefs, badges, FIELD(uint32_t, badges, 8), 10 - count, badge);
        }

        next = FIELD(uint32_t, badge, 8);
        FIELD(uint32_t, badge, 0) = ADDR(BadgeRef_Vtable);
        if (next != 0) {
            if (next == (uint32_t)badge) {
                obj = FIELD(uint32_t, badge, 4);
                if (obj != 0) {
                    vtable = ((uint32_t *)obj)[0];
                    fn = ((uint32_t *)vtable)[0];
                    CALL_THIS(fn, (void *)obj, 1);
                }
            } else {
                FIELD(uint32_t, (void *)next, 0xc) = FIELD(uint32_t, badge, 0xc);
                FIELD(uint32_t, (void *)FIELD(uint32_t, badge, 0xc), 8) = next;
            }
        }
    }

    FIELD(uint32_t, table, 0xbd8) = 0;
    FIELD(uint32_t, table, 0xbd4) = 0;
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
