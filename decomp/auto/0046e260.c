#include "../types/button.h"
#include "../types/deck_card_info.h"

/* Deck-edit screen init: builds the wallpaper path, sets up the buttons, and checks for a saved deck.ydc */
GAME_FN(0x46e260, THISCALL, uint32_t, DeckEdit_Init, (uint8_t *self)) {
    uint32_t wallpaper[4];
    uint32_t prefix[4];
    uint32_t path[4];
    uint32_t button_input[4];
    uint32_t deck_name[4];
    uint8_t alloc[2];
    uint32_t wallpaper_str, prefix_str;
    uint32_t result, vtbl, length, i;
    uint8_t *deck_file, *dest;

    DeckEdit_Current = (uint32_t)self;
    CALL(KeyBindings_IgnoreUntilUpdate, *(uint32_t *)(self + 0xc) + 0x410);
    {
        uint32_t mouse = *(uint32_t *)(self + 0xc) + 0x248;
        uint32_t mouse_vtbl = *(uint32_t *)mouse;
        CALL_THIS(*(uint32_t *)(mouse_vtbl + 0x18), mouse);
    }

    wallpaper_str = CALL(String_Construct, (uint32_t)wallpaper,
                         (uint32_t)STR(0x5ec3d8, "deck_c/kabegami.txt"), (uint32_t)&alloc[0]);
    prefix_str = CALL(String_Construct, (uint32_t)prefix,
                      (uint32_t)STR(0x5eb5e0, "Mege/y/"), (uint32_t)&alloc[1]);
    CALL(String_Concat, (uint32_t)path, prefix_str, wallpaper_str);
    vtbl = *(uint32_t *)(self + 0x10);
    CALL_THIS(*(uint32_t *)vtbl, (uint32_t)(self + 0x10), path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, (uint32_t)prefix, 1);
    CALL(String_Tidy, (uint32_t)wallpaper, 1);

    CALL(DeckCardInfo_SetMode, &FIELD(DeckCardInfo, self, 0xa0), 0);

    result = CALL(Mouse_Get);
    button_input[0] = ADDR(InputRef_Vtable);
    button_input[1] = result;
    button_input[2] = 0;
    button_input[3] = 0;
    CALL(Button_Load, &FIELD(Button, self, 0x5f78), (uint32_t)STR(0x5ec44c, "deck_c/btn_back.txt"),
         button_input[0], button_input[1], button_input[2], button_input[3]);

    result = CALL(Mouse_Get);
    button_input[0] = ADDR(InputRef_Vtable);
    button_input[1] = result;
    button_input[2] = 0;
    button_input[3] = 0;
    CALL(Button_Load, &FIELD(Button, self, 0x6040), (uint32_t)STR(0x5ec438, "deck_c/btn_Save.txt"),
         button_input[0], button_input[1], button_input[2], button_input[3]);

    result = CALL(Mouse_Get);
    button_input[0] = ADDR(InputRef_Vtable);
    button_input[1] = result;
    button_input[2] = 0;
    button_input[3] = 0;
    CALL(Button_Load, &FIELD(Button, self, 0x6108), (uint32_t)STR(0x5ec424, "deck_c/btn_Load.txt"),
         button_input[0], button_input[1], button_input[2], button_input[3]);

    vtbl = *(uint32_t *)(self + 0x5254);
    *(uint32_t *)(self + 0x535c) = 0;
    *(uint32_t *)(self + 0x52d4) = 0xffffd8f1;
    *(uint8_t *)(self + 0x52d8) = 0;
    CALL_THIS(*(uint32_t *)(vtbl + 0x68), (uint32_t)(self + 0x5254), 0x1cd, 0x258, 0);

    if (CALL(Save_IsReadOnly) == 0) {
        CALL(Save_Reload);
        /* deck.ydc, built on the allocator byte the prefix string got */
        ((uint8_t *)deck_name)[0] = alloc[1];
        CALL(String_Tidy, (uint32_t)deck_name, 0);
        deck_file = (uint8_t *)STR(0x5eb6dc, "deck.ydc");
        length = 0;
        while (deck_file[length] != 0) length++;
        if ((uint8_t)CALL(String_Reserve, (uint32_t)deck_name, length, 1) != 0) {
            dest = (uint8_t *)deck_name[1];
            for (i = 0; i < length; i++) dest[i] = deck_file[i];
            CALL(String_SetLength, (uint32_t)deck_name, length);
        }
        result = CALL(DeckFile_GetCurrent);
        result = CALL(DeckStore_LoadMyDeck, result, deck_name[0], deck_name[1], deck_name[2], deck_name[3]);
        *(uint8_t *)(self + 0x5360) = ((int32_t)result > 0);
    } else {
        *(uint8_t *)(self + 0x5360) = 0;
    }

    CALL(DeckTable_Load, (uint32_t)(self + 0x536c), 0, 1);
    *(uint32_t *)(self + 0x6b4) = (uint32_t)(self + 0x536c);
    *(uint8_t *)((uint32_t)Game_Instance + 0x389) = 0;
    return CALL(Sound_Play, 0x20000003, 0xf);
}
