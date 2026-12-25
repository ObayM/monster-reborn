#include "../types/trunk_panel.h"

/* builds the "deck_c/font.txt" layout path in a stack string, three ways the original constructors did it */
static void CopyFontString(uint32_t dst, uint32_t src, uint32_t count) {
    for (uint32_t i = 0; i < count; i++) {
        ((uint8_t *)(uintptr_t)dst)[i] = ((const uint8_t *)(uintptr_t)src)[i];
    }
}

static void MakeFontPath(uint32_t path, uint8_t alloc, int set_length) {
    *(uint8_t *)(uintptr_t)path = alloc;
    CALL(String_Tidy, path, 0);
    if ((uint8_t)CALL(String_Reserve, path, 15, 1) != 0) {
        uint32_t text = *(uint32_t *)(uintptr_t)(path + 4);
        CopyFontString(text, STR(0x5ec3c8, "deck_c/font.txt"), 15);
        if (set_length) {
            CALL(String_SetLength, path, 15);
        } else {
            *(uint32_t *)(uintptr_t)(path + 8) = 15;
            text = *(uint32_t *)(uintptr_t)(path + 4);
            ((uint8_t *)(uintptr_t)text)[15] = 0;
        }
    }
}

static void MakeFontPathEmpty(uint32_t path, uint8_t alloc) {
    *(uint8_t *)(uintptr_t)path = alloc;
    *(uint32_t *)(uintptr_t)(path + 4) = 0;
    *(uint32_t *)(uintptr_t)(path + 8) = 0;
    *(uint32_t *)(uintptr_t)(path + 12) = 0;
    if ((uint8_t)CALL(String_Reserve, path, 15, 1) != 0) {
        uint32_t text = *(uint32_t *)(uintptr_t)(path + 4);
        CopyFontString(text, STR(0x5ec3c8, "deck_c/font.txt"), 15);
        CALL(String_SetLength, path, 15);
    }
}

static void MakeFontPathAssigned(uint32_t path, uint8_t alloc) {
    *(uint8_t *)(uintptr_t)path = alloc;
    *(uint32_t *)(uintptr_t)(path + 4) = 0;
    *(uint32_t *)(uintptr_t)(path + 8) = 0;
    *(uint32_t *)(uintptr_t)(path + 12) = 0;
    CALL(String_AssignN, path, STR(0x5ec3c8, "deck_c/font.txt"), 15);
}

/* constructs the deck screen object and its widgets */
GAME_FN(0x46bae0, THISCALL, uint32_t, TrunkPanel_Construct, (uint32_t self)) {
    uint8_t *base = (uint8_t *)(uintptr_t)self;
    uint32_t font_path[4];
    uint32_t font_path_addr = (uint32_t)(uintptr_t)font_path;
    uint32_t name_buffer[4];
    uint32_t directory_buffer[4];
    uint32_t path_buffer[4];
    uint8_t list_alloc = ORIG_STACK(uint8_t, 0x12);
    uint8_t font_alloc = ORIG_STACK(uint8_t, 0x13);
    uint32_t users, pictures, mouse, name_string, directory_string, vtable;
    uint32_t file_entry, position_entry, button, pos_x, pos_y, origin_x, origin_y;

    CALL(ScreenObject_Construct, self, 1);
    CALL(TrunkBar_Construct, self + 0x10);

    FIELD(uint32_t, base, 0x100) = 0;
    FIELD(uint32_t, base, 0x104) = 0;
    FIELD(uint8_t, base, 0x108) = 0;
    FIELD(uint32_t, base, 0x10c) = 0xffffffff;
    FIELD(uint32_t, base, 0x110) = 0xfffffffe;
    FIELD(uint32_t, base, 0x114) = 0xffffffff;
    FIELD(uint32_t, base, 0x118) = 1;

    CALL(ImageList_Construct, self + 0x11c);
    FIELD(uint8_t, base, 0x198) = list_alloc;
    CALL(String_Tidy, self + 0x198, 0);
    FIELD(uint32_t, base, 0x11c) = ADDR(Layout_Vtable);

    CALL(Surface_Construct, self + 0x1a8);

    CALL(Array_ConstructEach, self + 0x22c, 0xc8, 8, AT_Button_Construct, AT_Button_Destruct);
    CALL(Array_ConstructEach, self + 0x86c, 0xdc, 0xa, AT_TextSprite_Init, AT_TextSprite_Destruct);
    CALL(Array_ConstructEach, self + 0x1104, 0xd8, 0xa, AT_Label_Construct, AT_Label_Destruct);
    CALL(Array_ConstructEach, self + 0x1974, 0xd8, 0xa, AT_Label_Construct, AT_Label_Destruct);
    CALL(Array_ConstructEach, self + 0x21e4, 0xd8, 0xa, AT_Label_Construct, AT_Label_Destruct);
    CALL(Array_ConstructEach, self + 0x2a54, 0xd8, 0xa, AT_Label_Construct, AT_Label_Destruct);
    CALL(Array_ConstructEach, self + 0x32c4, 0xd8, 0xa, AT_Label_Construct, AT_Label_Destruct);

    CALL(ScreenObject_Construct, self + 0x3b34, 1);
    CALL(Surface_Construct, self + 0x3b44);

    FIELD(uint8_t, base, 0x3be0) = 1;
    FIELD(uint32_t, base, 0x3bd0) = 0xffffffff;
    FIELD(uint32_t, base, 0x3bdc) = 0xffffffff;
    FIELD(uint8_t, base, 0x3bf4) = 0;
    FIELD(uint8_t, base, 0x3bf5) = 0;
    FIELD(uint8_t, base, 0x3bf6) = 0;
    FIELD(uint8_t, base, 0x3bf7) = 0;
    FIELD(uint8_t, base, 0x3bf8) = 1;
    FIELD(uint32_t, base, 0x3bfc) = 0;
    FIELD(uint8_t, base, 0x3c01) = 1;
    FIELD(uint8_t, base, 0x3c02) = 0;
    FIELD(uint8_t, base, 0x3c08) = 0;
    FIELD(uint8_t, base, 0x3c09) = 1;
    FIELD(uint32_t, base, 0x3b34) = ADDR(Label_Vtable);
    FIELD(uint32_t, base, 0x3bd8) = 0;
    FIELD(uint32_t, base, 0x3bd4) = 0;
    FIELD(uint32_t, base, 0x3be8) = 0x10000;
    FIELD(uint32_t, base, 0x3be4) = 0x10000;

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
    FIELD(uint8_t, base, 0x3c0a) = 0;
    FIELD(uint32_t, base, 0x3c04) = mouse;

    CALL(ScreenObject_Construct, self + 0x3c0c, 1);
    CALL(Surface_Construct, self + 0x3c1c);

    FIELD(uint8_t, base, 0x3cb8) = 1;
    FIELD(uint32_t, base, 0x3ca8) = 0xffffffff;
    FIELD(uint32_t, base, 0x3cb4) = 0xffffffff;
    FIELD(uint8_t, base, 0x3ccc) = 0;
    FIELD(uint8_t, base, 0x3ccd) = 0;
    FIELD(uint8_t, base, 0x3cce) = 0;
    FIELD(uint8_t, base, 0x3ccf) = 0;
    FIELD(uint8_t, base, 0x3cd0) = 1;
    FIELD(uint32_t, base, 0x3cd4) = 0;
    FIELD(uint8_t, base, 0x3cd9) = 1;
    FIELD(uint8_t, base, 0x3cda) = 0;
    FIELD(uint8_t, base, 0x3ce0) = 0;
    FIELD(uint8_t, base, 0x3ce1) = 1;
    FIELD(uint32_t, base, 0x3c0c) = ADDR(Label_Vtable);
    FIELD(uint32_t, base, 0x3cb0) = 0;
    FIELD(uint32_t, base, 0x3cac) = 0;
    FIELD(uint32_t, base, 0x3cc0) = 0x10000;
    FIELD(uint32_t, base, 0x3cbc) = 0x10000;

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
    FIELD(uint8_t, base, 0x3ce2) = 0;
    FIELD(uint32_t, base, 0x3cdc) = mouse;

    FIELD(uint32_t, base, 0x3ce4) = 0;
    CALL(Array_ConstructEach, self + 0x3ce8, 0xd8, 0xa, AT_Label_Construct, AT_Label_Destruct);
    CALL(Array_ConstructEach, self + 0x4558, 0xd8, 0xa, AT_Label_Construct, AT_Label_Destruct);

    FIELD(uint32_t, base, 0) = ADDR(TrunkPanel_Vtable);
    TrunkPanel_Current = (TrunkPanel *)self;
    TrunkPanel_SlideX = 0;
    TrunkPanel_ScrollPending = 0;
    TrunkPanel_ListStale = 0;

    name_string = CALL(String_Construct, name_buffer, STR(0x5ec3ec, "deck_c/kaban_list.txt"), &list_alloc);
    directory_string = CALL(String_Construct, directory_buffer, STR(0x5eb5e0, "Mege/y/"), &font_alloc);
    CALL(String_Concat, path_buffer, directory_string, name_string);
    vtable = FIELD(uint32_t, base, 0x11c);
    CALL_THIS(*(uint32_t *)(uintptr_t)vtable, self + 0x11c, path_buffer[0], path_buffer[1],
        path_buffer[2], path_buffer[3]);
    CALL(String_Tidy, directory_buffer, 1);
    CALL(String_Tidy, name_buffer, 1);

    vtable = FIELD(uint32_t, base, 0x1a8);
    FIELD(uint8_t, base, 4) = 1;
    FIELD(uint32_t, base, 0xc) = 0x7d0;
    CALL_THIS(*(uint32_t *)(uintptr_t)(vtable + 0x68), self + 0x1a8, 0xe6, 0x258, 0);
    CALL(Surface_SetFillColor, self + 0x1a8, 0xff55);
    CALL(Surface_FillRect, self + 0x1a8, 0);
    vtable = FIELD(uint32_t, base, 0x1a8);
    CALL_THIS(*(uint32_t *)(uintptr_t)(vtable + 0x60), self + 0x1a8, 0x55, 0xff, 0);

    FIELD(uint8_t, base, 0x222) = 1;

    file_entry = ADDR(TrunkPanel_ButtonFiles);
    position_entry = ADDR(TrunkPanel_ButtonPositions);
    button = self + 0x22c;
    while (file_entry < ADDR(SortPanel_ButtonFiles)) {
        uint32_t mouse_id = CALL(Mouse_Get);
        uint32_t file_name = *(uint32_t *)(uintptr_t)file_entry;
        CALL(Button_Load, button, file_name, ADDR(InputRef_Vtable), mouse_id, 0, 0);
        pos_x = *(uint32_t *)(uintptr_t)position_entry;
        pos_y = *(uint32_t *)(uintptr_t)(position_entry + 4);
        vtable = *(uint32_t *)(uintptr_t)button;
        CALL_THIS(*(uint32_t *)(uintptr_t)(vtable + 0x10), button, pos_x, pos_y);
        FIELD(uint32_t, button, 0xc) = 0x7d1;
        file_entry += 4;
        position_entry += 8;
        button += 0xc8;
    }

    MakeFontPath(font_path_addr, font_alloc, 1);
    CALL(Label_LoadLayout, self + 0x3b34, font_path[0], font_path[1], font_path[2], font_path[3]);
    CALL(Label_SetPicture, self + 0x3b34, 0xa, 0x59);
    FIELD(uint32_t, base, 0x3b40) = 0x7d2;
    CALL(Label_SetCell, self + 0x3b34, 0);

    MakeFontPath(font_path_addr, font_alloc, 1);
    CALL(Label_LoadLayout, self + 0x3c0c, font_path[0], font_path[1], font_path[2], font_path[3]);
    CALL(Label_SetPicture, self + 0x3c0c, 0xb, 0x16);
    FIELD(uint32_t, base, 0x3c18) = 0x7d1;
    CALL(Label_SetCell, self + 0x3c0c, 0);

    FIELD(uint8_t, base, 0x3ccc) = 1;
    FIELD(uint32_t, base, 0x3cd4) = 7;

    for (uint32_t i = 0; i < 10; i++) {
        uint32_t row_offset = i * 0x37;
        uint32_t name_font = self + 0x8ec + i * 0xdc;
        uint32_t row_base = self + 0x2288 + i * 0xd8;

        CALL(Font_SetShadowColor, name_font, 0xffffffff);
        uint32_t face_id = CALL(Language_AdjustId, 1);
        CALL(Font_SetFaceByIndex, name_font, face_id);
        CALL(Font_SetHeight, name_font, 0xe);
        CALL(Font_SetWeight, name_font, 0x2bc);

        MakeFontPath(font_path_addr, font_alloc, 0);
        CALL(Label_LoadLayout, row_base - 0x1184, font_path[0], font_path[1], font_path[2], font_path[3]);
        CALL(Label_SetPicture, row_base - 0x1184, 5, 0);
        *(uint8_t *)(uintptr_t)(row_base - 0x1180) = 0;

        MakeFontPath(font_path_addr, font_alloc, 0);
        CALL(Label_LoadLayout, row_base - 0x914, font_path[0], font_path[1], font_path[2], font_path[3]);
        *(uint8_t *)(uintptr_t)(row_base - 0x910) = 0;
        CALL(Label_SetPicture, row_base - 0x914, 5, 0);

        MakeFontPath(font_path_addr, font_alloc, 0);
        CALL(Label_LoadLayout, row_base - 0xa4, font_path[0], font_path[1], font_path[2], font_path[3]);
        CALL(Label_SetPicture, row_base - 0xa4, 7, 0x10);
        *(uint8_t *)(uintptr_t)(row_base - 0xa0) = 0;

        origin_y = GAME_VAR(uint32_t, ADDR(TrunkPanel_ListOriginY));
        origin_x = GAME_VAR(uint32_t, ADDR(TrunkPanel_ListOriginX));
        *(uint32_t *)(uintptr_t)(row_base - 4) = origin_x + 0x68;
        *(uint32_t *)(uintptr_t)(row_base) = row_offset + origin_y + 0x1b;

        MakeFontPathAssigned(font_path_addr, font_alloc);
        CALL(Label_LoadLayout, row_base + 0x7cc, font_path[0], font_path[1], font_path[2], font_path[3]);
        CALL(Label_SetPicture, row_base + 0x7cc, 8, 0x10);
        *(uint8_t *)(uintptr_t)(row_base + 0x7d0) = 0;

        origin_y = GAME_VAR(uint32_t, ADDR(TrunkPanel_ListOriginY));
        origin_x = GAME_VAR(uint32_t, ADDR(TrunkPanel_ListOriginX));
        *(uint32_t *)(uintptr_t)(row_base + 0x86c) = origin_x + 0x78;
        *(uint32_t *)(uintptr_t)(row_base + 0x870) = row_offset + origin_y + 0x1b;

        MakeFontPathAssigned(font_path_addr, font_alloc);
        CALL(Label_LoadLayout, row_base + 0x103c, font_path[0], font_path[1], font_path[2], font_path[3]);
        CALL(Label_SetPicture, row_base + 0x103c, 6, 0xb);
        *(uint8_t *)(uintptr_t)(row_base + 0x1040) = 0;

        origin_y = GAME_VAR(uint32_t, ADDR(TrunkPanel_ListOriginY));
        origin_x = GAME_VAR(uint32_t, ADDR(TrunkPanel_ListOriginX));
        *(uint32_t *)(uintptr_t)(row_base + 0x10dc) = origin_x + 0xa0;
        *(uint32_t *)(uintptr_t)(row_base + 0x10e0) = row_offset + origin_y + 0x1f;
    }

    MakeFontPathEmpty(font_path_addr, font_alloc);
    CALL(Label_LoadLayout, self + 0x3ce8, font_path[0], font_path[1], font_path[2], font_path[3]);

    MakeFontPathEmpty(font_path_addr, font_alloc);
    CALL(Label_LoadLayout, self + 0x4558, font_path[0], font_path[1], font_path[2], font_path[3]);

    for (uint32_t i = 0; i < 10; i++) {
        uint32_t copies = self + 0x3ce8 + i * 0xd8;
        uint32_t limits = self + 0x4558 + i * 0xd8;

        CALL(Label_SetPicture, copies, 2, 0);
        *(uint8_t *)(uintptr_t)(copies + 4) = 1;
        *(uint32_t *)(uintptr_t)(copies + 0xc) = 0x7e4;
        CALL(TrunkPanel_SetCount, self, i, 0x63);

        CALL(Label_SetPicture, limits, 0xe, 0x10);
        *(uint8_t *)(uintptr_t)(limits + 4) = 1;
        *(uint32_t *)(uintptr_t)(limits + 0xc) = 0x7e4;
        CALL(Label_SetCell, limits, 1);
    }

    return self;
}
