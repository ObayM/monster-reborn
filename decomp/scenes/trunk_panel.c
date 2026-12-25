/* Trunk list beside the deck, construction and sorting */
#include "../types/asset_list.h"
#include "../types/card_tile.h"
#include "../types/deck_table.h"
#include "../types/trunk_panel.h"

/* builds the "deck_c/font.txt" layout path in a stack string, three ways the original constructors did it */
static void CopyFontString(uint32_t dst, uint32_t src, uint32_t count) {
    for (uint32_t i = 0; i < count; i++) {
        ((uint8_t *)(uintptr_t)dst)[i] = ((const uint8_t *)(uintptr_t)src)[i];
    }
}

static void MakeFontPath(uint32_t address, uint8_t alloc, int set_length) {
    String *path = (String *)(uintptr_t)address;
    path->alloc = alloc;
    CALL(String_Tidy, path, 0);
    if ((uint8_t)CALL(String_Reserve, path, 15, 1) != 0) {
        char *text = path->text;
        CopyFontString((uint32_t)text, STR(0x5ec3c8, "deck_c/font.txt"), 15);
        if (set_length) {
            CALL(String_SetLength, path, 15);
        } else {
            path->length = 15;
            text = path->text;
            text[15] = 0;
        }
    }
}

static void MakeFontPathEmpty(uint32_t address, uint8_t alloc) {
    String *path = (String *)(uintptr_t)address;
    path->alloc = alloc;
    path->text = NULL;
    path->length = 0;
    path->room = 0;
    if ((uint8_t)CALL(String_Reserve, path, 15, 1) != 0) {
        char *text = path->text;
        CopyFontString((uint32_t)text, STR(0x5ec3c8, "deck_c/font.txt"), 15);
        CALL(String_SetLength, path, 15);
    }
}

static void MakeFontPathAssigned(uint32_t address, uint8_t alloc) {
    String *path = (String *)(uintptr_t)address;
    path->alloc = alloc;
    path->text = NULL;
    path->length = 0;
    path->room = 0;
    CALL(String_AssignN, path, STR(0x5ec3c8, "deck_c/font.txt"), 15);
}

/* the stores of the Label constructor, which is inlined twice below */
static void Label_InitFields(Label *label) {
    label->unknown_ac = 1;
    label->shown_picture = -1;
    label->shown = -1;
    label->draws_cell = 0;
    label->held = 0;
    label->released = 0;
    label->clicked = 0;
    label->unknown_c4 = 1;
    label->held_step = 0;
    label->takes_left = 1;
    label->takes_right = 0;
    label->centered = 0;
    label->enabled = 1;
    label->base.vtbl = ADDR(Label_Vtable);
    label->y = 0;
    label->x = 0;
    label->scale_y = 0x10000;
    label->scale_x = 0x10000;
}

/* constructs the deck screen object and its widgets */
GAME_FN(0x46bae0, THISCALL, uint32_t, TrunkPanel_Construct, (uint32_t self)) {
    uint32_t font_path[4];
    uint32_t font_path_addr = (uint32_t)(uintptr_t)font_path;
    uint32_t name_buffer[4];
    uint32_t directory_buffer[4];
    uint32_t path_buffer[4];
    uint8_t list_alloc = ORIG_STACK(uint8_t, 0x12);
    uint8_t font_alloc = ORIG_STACK(uint8_t, 0x13);
    uint32_t users, pictures, mouse, name_string, directory_string;
    uint32_t file_entry, position_entry, button, pos_x, pos_y, origin_x, origin_y;

    TrunkPanel *panel = (TrunkPanel *)self;

    CALL(ScreenObject_Construct, self, 1);
    CALL(TrunkBar_Construct, &panel->scroll);

    panel->sliding = 0;
    panel->open = 0;
    panel->toggled = 0;
    panel->time = -1;
    panel->was_open = -2;
    panel->sort = -1;
    panel->sort_variant = 1;

    CALL(ImageList_Construct, &panel->pictures);
    panel->pictures.name.alloc = list_alloc;
    CALL(String_Tidy, &panel->pictures.name, 0);
    panel->pictures.list.vtbl = ADDR(Layout_Vtable);

    CALL(Surface_Construct, &panel->surface);

    CALL(Array_ConstructEach, &panel->buttons[0], 0xc8, 8, AT_Button_Construct, AT_Button_Destruct);
    CALL(Array_ConstructEach, &panel->names[0], 0xdc, 0xa, AT_TextSprite_Init, AT_TextSprite_Destruct);
    CALL(Array_ConstructEach, &panel->columns[0][0], 0xd8, 0xa, AT_Label_Construct, AT_Label_Destruct);
    CALL(Array_ConstructEach, &panel->columns[1][0], 0xd8, 0xa, AT_Label_Construct, AT_Label_Destruct);
    CALL(Array_ConstructEach, &panel->columns[2][0], 0xd8, 0xa, AT_Label_Construct, AT_Label_Destruct);
    CALL(Array_ConstructEach, &panel->columns[3][0], 0xd8, 0xa, AT_Label_Construct, AT_Label_Destruct);
    CALL(Array_ConstructEach, &panel->columns[4][0], 0xd8, 0xa, AT_Label_Construct, AT_Label_Destruct);

    CALL(ScreenObject_Construct, &panel->sort_kind, 1);
    CALL(Surface_Construct, &panel->sort_kind.surface);

    Label_InitFields(&panel->sort_kind);

    users = Label_Users;
    Label_Users = users + 1;
    if (users == 0) {
        pictures = CALL(Mem_Alloc, 0x8c);
        if (pictures == 0) {
            Label_Pictures = 0;
        } else {
            CALL(ImageList_Construct, pictures);
            CALL(Vector_ConstructWithAlloc, pictures + 0x7c, &list_alloc);
            *(uint32_t *)(uintptr_t)pictures = ADDR(Layout_Vtable);
            Label_Pictures = pictures;
        }
    }
    mouse = (uint32_t)Mouse_Object;
    panel->sort_kind.opaque = 0;
    panel->sort_kind.mouse = (void *)mouse;

    CALL(ScreenObject_Construct, &panel->sort_order, 1);
    CALL(Surface_Construct, &panel->sort_order.surface);

    Label_InitFields(&panel->sort_order);

    users = Label_Users;
    Label_Users = users + 1;
    if (users == 0) {
        pictures = CALL(Mem_Alloc, 0x8c);
        if (pictures == 0) {
            Label_Pictures = 0;
        } else {
            CALL(ImageList_Construct, pictures);
            CALL(Vector_ConstructWithAlloc, pictures + 0x7c, &list_alloc);
            *(uint32_t *)(uintptr_t)pictures = ADDR(Layout_Vtable);
            Label_Pictures = pictures;
        }
    }
    mouse = (uint32_t)Mouse_Object;
    panel->sort_order.opaque = 0;
    panel->sort_order.mouse = (void *)mouse;

    panel->blend = 0;
    CALL(Array_ConstructEach, &panel->copies[0], 0xd8, 0xa, AT_Label_Construct, AT_Label_Destruct);
    CALL(Array_ConstructEach, &panel->limits[0], 0xd8, 0xa, AT_Label_Construct, AT_Label_Destruct);

    panel->base.vtbl = ADDR(TrunkPanel_Vtable);
    TrunkPanel_Current = (TrunkPanel *)self;
    TrunkPanel_SlideX = 0;
    TrunkPanel_ScrollPending = 0;
    TrunkPanel_ListStale = 0;

    name_string = CALL(String_Construct, name_buffer, STR(0x5ec3ec, "deck_c/kaban_list.txt"), &list_alloc);
    directory_string = CALL(String_Construct, directory_buffer, STR(0x5eb5e0, "Mege/y/"), &font_alloc);
    CALL(String_Concat, path_buffer, directory_string, name_string);
    VCALL(&panel->pictures, ASSETLIST_LOAD_FROM_FILE, path_buffer[0], path_buffer[1], path_buffer[2], path_buffer[3]);
    CALL(String_Tidy, directory_buffer, 1);
    CALL(String_Tidy, name_buffer, 1);

    panel->base.active = 1;
    panel->base.layer = 0x7d0;
    VCALL(&panel->surface, SURFACE_CREATE_CLEARED, 0xe6, 0x258, 0);
    CALL(Surface_SetFillColor, &panel->surface, 0xff55);
    CALL(Surface_FillRect, &panel->surface, 0);
    VCALL(&panel->surface, SURFACE_SET_KEY_BYTES, 0x55, 0xff, 0);

    ((uint8_t *)&panel->surface)[0x7a] = 1;

    file_entry = ADDR(TrunkPanel_ButtonFiles);
    position_entry = ADDR(TrunkPanel_ButtonPositions);
    button = (uint32_t)&panel->buttons[0];
    while (file_entry < ADDR(SortPanel_ButtonFiles)) {
        uint32_t mouse_id = CALL(Mouse_Get);
        uint32_t file_name = *(uint32_t *)(uintptr_t)file_entry;
        CALL(Button_Load, button, file_name, ADDR(InputRef_Vtable), mouse_id, 0, 0);
        pos_x = *(uint32_t *)(uintptr_t)position_entry;
        pos_y = *(uint32_t *)(uintptr_t)(position_entry + 4);
        VCALL(button, BUTTON_SET_POS, pos_x, pos_y);
        ((ScreenObject *)button)->layer = 0x7d1;
        file_entry += 4;
        position_entry += 8;
        button += sizeof(Button);
    }

    MakeFontPath(font_path_addr, font_alloc, 1);
    CALL(Label_LoadLayout, &panel->sort_kind, font_path[0], font_path[1], font_path[2], font_path[3]);
    CALL(Label_SetPicture, &panel->sort_kind, 0xa, 0x59);
    panel->sort_kind.base.layer = 0x7d2;
    CALL(Label_SetCell, &panel->sort_kind, 0);

    MakeFontPath(font_path_addr, font_alloc, 1);
    CALL(Label_LoadLayout, &panel->sort_order, font_path[0], font_path[1], font_path[2], font_path[3]);
    CALL(Label_SetPicture, &panel->sort_order, 0xb, 0x16);
    panel->sort_order.base.layer = 0x7d1;
    CALL(Label_SetCell, &panel->sort_order, 0);

    panel->sort_order.draws_cell = 1;
    panel->sort_order.held_step = 7;

    for (uint32_t i = 0; i < 10; i++) {
        uint32_t row_offset = i * 0x37;
        uint32_t name_font = self + 0x8ec + i * 0xdc;

        CALL(Font_SetShadowColor, name_font, 0xffffffff);
        uint32_t face_id = CALL(Language_AdjustId, 1);
        CALL(Font_SetFaceByIndex, name_font, face_id);
        CALL(Font_SetHeight, name_font, 0xe);
        CALL(Font_SetWeight, name_font, 0x2bc);

        MakeFontPath(font_path_addr, font_alloc, 0);
        CALL(Label_LoadLayout, &panel->columns[0][i], font_path[0], font_path[1], font_path[2], font_path[3]);
        CALL(Label_SetPicture, &panel->columns[0][i], 5, 0);
        panel->columns[0][i].base.active = 0;

        MakeFontPath(font_path_addr, font_alloc, 0);
        CALL(Label_LoadLayout, &panel->columns[1][i], font_path[0], font_path[1], font_path[2], font_path[3]);
        panel->columns[1][i].base.active = 0;
        CALL(Label_SetPicture, &panel->columns[1][i], 5, 0);

        MakeFontPath(font_path_addr, font_alloc, 0);
        CALL(Label_LoadLayout, &panel->columns[2][i], font_path[0], font_path[1], font_path[2], font_path[3]);
        CALL(Label_SetPicture, &panel->columns[2][i], 7, 0x10);
        panel->columns[2][i].base.active = 0;

        origin_y = GAME_VAR(uint32_t, ADDR(TrunkPanel_ListOriginY));
        origin_x = GAME_VAR(uint32_t, ADDR(TrunkPanel_ListOriginX));
        panel->columns[2][i].x = origin_x + 0x68;
        panel->columns[2][i].y = row_offset + origin_y + 0x1b;

        MakeFontPathAssigned(font_path_addr, font_alloc);
        CALL(Label_LoadLayout, &panel->columns[3][i], font_path[0], font_path[1], font_path[2], font_path[3]);
        CALL(Label_SetPicture, &panel->columns[3][i], 8, 0x10);
        panel->columns[3][i].base.active = 0;

        origin_y = GAME_VAR(uint32_t, ADDR(TrunkPanel_ListOriginY));
        origin_x = GAME_VAR(uint32_t, ADDR(TrunkPanel_ListOriginX));
        panel->columns[3][i].x = origin_x + 0x78;
        panel->columns[3][i].y = row_offset + origin_y + 0x1b;

        MakeFontPathAssigned(font_path_addr, font_alloc);
        CALL(Label_LoadLayout, &panel->columns[4][i], font_path[0], font_path[1], font_path[2], font_path[3]);
        CALL(Label_SetPicture, &panel->columns[4][i], 6, 0xb);
        panel->columns[4][i].base.active = 0;

        origin_y = GAME_VAR(uint32_t, ADDR(TrunkPanel_ListOriginY));
        origin_x = GAME_VAR(uint32_t, ADDR(TrunkPanel_ListOriginX));
        panel->columns[4][i].x = origin_x + 0xa0;
        panel->columns[4][i].y = row_offset + origin_y + 0x1f;
    }

    MakeFontPathEmpty(font_path_addr, font_alloc);
    CALL(Label_LoadLayout, &panel->copies[0], font_path[0], font_path[1], font_path[2], font_path[3]);

    MakeFontPathEmpty(font_path_addr, font_alloc);
    CALL(Label_LoadLayout, &panel->limits[0], font_path[0], font_path[1], font_path[2], font_path[3]);

    for (uint32_t i = 0; i < 10; i++) {
        Label *copies = &panel->copies[i];
        Label *limits = &panel->limits[i];

        CALL(Label_SetPicture, copies, 2, 0);
        copies->base.active = 1;
        copies->base.layer = 0x7e4;
        CALL(TrunkPanel_SetCount, self, i, 0x63);

        CALL(Label_SetPicture, limits, 0xe, 0x10);
        limits->base.active = 1;
        limits->base.layer = 0x7e4;
        CALL(Label_SetCell, limits, 1);
    }

    return self;
}

GAME_DELETE(0x46c5d0, TrunkPanel_Delete, TrunkPanel_Destruct)

/* tears down the trunk panel: its rows, pictures, scroll bar and everything they share */
GAME_FN(0x46c5f0, THISCALL, uint32_t, TrunkPanel_Destruct, (TrunkPanel *self)) {
    self->base.vtbl = ADDR(TrunkPanel_Vtable);

    TrunkPanel_SlideX = 0;
    TrunkPanel_ScrollPending = 0;
    TrunkPanel_ListStale = 0;

    CALL(Array_DestructEach, self->limits, 0xd8, 10, AT_Label_Destruct);
    CALL(Array_DestructEach, self->copies, 0xd8, 10, AT_Label_Destruct);

    /* the sort order label gives up its share of the pictures all labels share */
    self->sort_order.base.vtbl = ADDR(Label_Vtable);
    {
        uint32_t users = Label_Users - 1;
        Label_Users = users;
        if (users == 0) {
            void *pictures = (void *)(uintptr_t)Label_Pictures;
            if (pictures) {
                VCALL(pictures, IMAGELIST_DELETE, 1);
                Label_Pictures = 0;
            }
        }
    }
    CALL(Surface_Destruct, &self->sort_order.surface);
    CALL(ScreenObject_Destruct, &self->sort_order.base);

    /* the sort kind label, the same again */
    self->sort_kind.base.vtbl = ADDR(Label_Vtable);
    {
        uint32_t users = Label_Users - 1;
        Label_Users = users;
        if (users == 0) {
            void *pictures = (void *)(uintptr_t)Label_Pictures;
            if (pictures) {
                VCALL(pictures, IMAGELIST_DELETE, 1);
                Label_Pictures = 0;
            }
        }
    }
    CALL(Surface_Destruct, &self->sort_kind.surface);
    CALL(ScreenObject_Destruct, &self->sort_kind.base);

    CALL(Array_DestructEach, self->columns[4], 0xd8, 10, AT_Label_Destruct);
    CALL(Array_DestructEach, self->columns[3], 0xd8, 10, AT_Label_Destruct);
    CALL(Array_DestructEach, self->columns[2], 0xd8, 10, AT_Label_Destruct);
    CALL(Array_DestructEach, self->columns[1], 0xd8, 10, AT_Label_Destruct);
    CALL(Array_DestructEach, self->columns[0], 0xd8, 10, AT_Label_Destruct);
    CALL(Array_DestructEach, self->names, 0xdc, 10, AT_TextSprite_Destruct);
    CALL(Array_DestructEach, self->buttons, 0xc8, 8, AT_Button_Destruct);

    CALL(Surface_Destruct, &self->surface);

    char *text = self->pictures.name.text;
    if (text) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count == 0u || count == 0xffu) CALL(Mem_Free, users);
        else *users = (uint8_t)(count - 1u);
    }
    String_Reset(&self->pictures.name);

    self->pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->pictures.list, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &self->pictures.list.images);
    CALL(OwnVec_Clear, &self->pictures.list.images);
    CALL(AssetList_Destruct, &self->pictures.list);

    CALL(String_Tidy, &self->scroll.pictures.name, 1);

    self->scroll.pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), &self->scroll.pictures.list, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &self->scroll.pictures.list.images);
    CALL(OwnVec_Clear, &self->scroll.pictures.list.images);
    CALL(AssetList_Destruct, &self->scroll.pictures.list);

    self->scroll.control.vtbl = ADDR(Control_Vtable);
    self->scroll.control.game.vtbl = ADDR(MouseRef_Vtable);

    {
        SharedRef *game = &self->scroll.control.game;
        SharedRef *next = game->next;
        if (next) {
            if (next == game) {
                /* the ring holds only this reference: let the referenced object go */
                void *obj = game->obj;
                if (obj)
                    VCALL(obj, 0x24, 1);
            } else {
                next->prev = game->prev;
                game->prev->next = game->next;
            }
            game->prev = NULL;
            game->next = NULL;
        }
        game->obj = NULL;
        game->vtbl = ADDR(BaseRef_Vtable);
    }

    return CALL(ScreenObject_Destruct, self);
}

/* Formats a copy count for one of the trunk list's ten lines; the line's label is switched off when the count is zero */
GAME_FN(0x46ca60, THISCALL, uint32_t, TrunkPanel_SetCount, (TrunkPanel *self, uint32_t idx, uint32_t val)) {
    uint32_t outgoing[5];
    String *text = (String *)outgoing;
    uint32_t *val_slot = &outgoing[4];
    uint8_t *frame = (uint8_t *)guest_frame();
    Label *label = &self->copies[idx];

    *val_slot = val;
    /* a slot of the original's own frame that String_Construct is handed */
    *(uint32_t *)(frame + 0x10) = (uint32_t)(uintptr_t)text;
    label->base.active = (val != 0);

    CALL(String_Construct, text, STR(0x5ec404, "%2d"), frame + 0x10);

    uint32_t *words = (uint32_t *)text;
    return CALL(Label_SetNumber, label, words[0], words[1], words[2], words[3], *val_slot);
}

/* Sorts the trunk list by the clicked column and updates the two sort labels */
GAME_FN(0x46cab0, THISCALL, void, TrunkPanel_SortBy, (TrunkPanel *self, int32_t column, uint8_t clicked)) {
    DeckTable *current = DeckTable_Current;
    Vector *trunk = &current->rows[DECK_ROW_TRUNK];
    if (trunk->first == NULL)
        return;
    if (((trunk->last - trunk->first) & 0xfffffff0u) == 0)
        return;

    int32_t variant;
    if (clicked == 0) {
        variant = self->sort_variant;
    } else if (column == -1) {
        variant = (self->sort != -1) ? 1 : self->sort_variant % 7 + 1;
    } else if (column <= 6 || column > 8) {
        variant = (self->sort == column) ? self->sort_variant % 6 + 1 : 2;
    } else {
        variant = 1;
    }

    int32_t cell = column + 1;
    FIELD(int32_t, current, 0xfc) = column;
    switch (column) {
    case 3:
        cell = 6;
        break;
    case 7:
    case 8:
        cell = column - 3;
        break;
    case -1:
        cell = 0;
        break;
    }

    CALL(Label_SetCell, &self->sort_kind, cell);
    CALL(Label_SetCell, &self->sort_order, variant - 1);

    DeckTable *deck = (DeckTable *)(uintptr_t)self->table;
    if (column != -1) {
        CALL(DeckTable_SortListSimple, deck, DECK_ROW_TRUNK, 7, 0, 0);
        CALL(DeckTable_FilterList, deck, DECK_ROW_TRUNK, column);
        deck->sort[DECK_ROW_TRUNK] = 0;
        CALL(DeckTable_SortListSimple, deck, DECK_ROW_TRUNK, variant, 0, 0);
        CALL(DeckTable_SortListSimple, deck, DECK_ROW_TRUNK, (variant == 2) ? 6 : 2, 0, 1);
    } else {
        CALL(DeckTable_FilterList, deck, DECK_ROW_TRUNK, -1);
        if (variant == 1) {
            CALL(DeckTable_SortList, deck, DECK_ROW_TRUNK, 1, 0, -1, -1, -1, 0);
        } else {
            CALL(DeckTable_SortList, deck, DECK_ROW_TRUNK, 7, 0, -1, -1, -1, 0);
            CALL(DeckTable_SortList, deck, DECK_ROW_TRUNK, 1, 0, -2, -1, -1, 0);
            if (variant != 7)
                CALL(DeckTable_SortList, deck, DECK_ROW_TRUNK, variant, 0, 7, 0, 6, 0);
        }
    }

    self->scroll.value = 0;
    TrunkPanel_ListStale = 1;
    TrunkPanel_ScrollPending = 1;
    self->sort = column;
    self->sort_variant = variant;
    CALL(TrunkPanel_ScrollToSelection, self, 1);
}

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

/* the number of 16 byte entries between two pointers, the sign extending shift written out */
static int32_t EntryCount(uint32_t last, uint32_t first) {
    uint32_t bytes = last - first;
    if (bytes & 0x80000000)
        return (int32_t)((bytes >> 4) | 0xf0000000);
    return (int32_t)(bytes >> 4);
}

/* Looks for the selected card in the shown trunk list again when asked to, then updates the pointed card. */
GAME_FN(0x46cdc0, THISCALL, void, TrunkPanel_ScrollToSelection, (TrunkPanel *self, uint32_t search)) {
    DeckTable *table = (DeckTable *)self->table;
    Vector *tiles = &table->rows[DECK_ROW_TRUNK];
    if (tiles->first == 0 || (((uint32_t)tiles->last - (uint32_t)tiles->first) & 0xfffffff0) == 0)
        return;

    if ((uint8_t)search != 0) {
        uint32_t card = table->selected_card;
        int found = 0;
        for (int32_t i = 0; ; i++) {
            table = (DeckTable *)self->table;
            Vector *shown = &table->shown[DECK_ROW_TRUNK];
            int32_t count = 0;
            if (shown->first != 0)
                count = EntryCount((uint32_t)shown->last, (uint32_t)shown->first);
            if (i >= count)
                break;

            if (((CardEntry *)((SharedRef *)shown->first)[i].obj)->card == card) {
                table->selected = i;
                table->selected_row = DECK_ROW_TRUNK;
                found = 1;
            }
        }
        if (!found) {
            table = (DeckTable *)self->table;
            table->selected_row = -1;
            table->selected = -1;
        }
    }

    if (DeckTable_PointedTile != 0) {
        if (((CardTile *)DeckTable_PointedTile)->row == DECK_ROW_TRUNK)
            CALL(TrunkPanel_UpdatePointedCard, self);
        return;
    }
    if (((DeckTable *)self->table)->selected != -1)
        CALL(TrunkPanel_UpdatePointedCard, self);
}

/* starts opening or closing the trunk panel and plays a sound */
GAME_FN(0x46cea0, THISCALL, uint32_t, TrunkPanel_Toggle, (TrunkPanel *self)) {
    self->sliding = self->open == 0 ? 1 : 2;
    self->toggled = 1;
    return CALL(Sound_Play, 0x10000010, 0);
}
