#include "../types/asset_list.h"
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
    label->unknown_9c = -1;
    label->unknown_a8 = -1;
    label->unknown_b8[8] = 0;
    label->unknown_b8[9] = 0;
    label->unknown_b8[0xa] = 0;
    label->unknown_b8[0xb] = 0;
    label->unknown_b8[0xc] = 1;
    *(uint32_t *)&label->unknown_b8[0x10] = 0;
    label->unknown_b8[0x15] = 1;
    label->unknown_b8[0x16] = 0;
    label->unknown_b8[0x1c] = 0;
    label->unknown_b8[0x1d] = 1;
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
    panel->sort_kind.unknown_b8[0x1e] = 0;
    *(uint32_t *)&panel->sort_kind.unknown_b8[0x18] = mouse;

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
    panel->sort_order.unknown_b8[0x1e] = 0;
    *(uint32_t *)&panel->sort_order.unknown_b8[0x18] = mouse;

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

    panel->sort_order.unknown_b8[8] = 1;
    *(uint32_t *)&panel->sort_order.unknown_b8[0x10] = 7;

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
