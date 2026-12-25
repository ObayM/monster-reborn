#include "../types/button.h"
#include "../types/deck_card_info.h"
#include "../types/mouse.h"

/* Deck-edit screen init: builds the wallpaper path, sets up the buttons, and checks for a saved deck.ydc */
GAME_FN(0x46e260, THISCALL, uint32_t, DeckEdit_Init, (uint8_t *self)) {
    String wallpaper;
    String prefix;
    uint32_t path[4];
    uint8_t alloc[2];
    uint32_t mouse_obj, store, loaded;

    DeckEdit_Current = (uint32_t)self;
    CALL(KeyBindings_IgnoreUntilUpdate, FIELD(uint32_t, self, 0xc) + 0x410);
    MouseState *mouse = (MouseState *)(FIELD(uint32_t, self, 0xc) + 0x248);
    VCALL(mouse, 0x18);

    uint32_t wallpaper_str = CALL(String_Construct, &wallpaper, STR(0x5ec3d8, "deck_c/kabegami.txt"), &alloc[0]);
    uint32_t prefix_str = CALL(String_Construct, &prefix, STR(0x5eb5e0, "Mege/y/"), &alloc[1]);
    CALL(String_Concat, path, prefix_str, wallpaper_str);
    VCALL(self + 0x10, 0, path[0], path[1], path[2], path[3]);
    CALL(String_Tidy, &prefix, 1);
    CALL(String_Tidy, &wallpaper, 1);

    CALL(DeckCardInfo_SetMode, &FIELD(DeckCardInfo, self, 0xa0), 0);

    Button *buttons = (Button *)(self + 0x5f78);
    mouse_obj = CALL(Mouse_Get);
    CALL(Button_Load, &buttons[0], STR(0x5ec44c, "deck_c/btn_back.txt"), ADDR(InputRef_Vtable), mouse_obj, 0, 0);
    mouse_obj = CALL(Mouse_Get);
    CALL(Button_Load, &buttons[1], STR(0x5ec438, "deck_c/btn_Save.txt"), ADDR(InputRef_Vtable), mouse_obj, 0, 0);
    mouse_obj = CALL(Mouse_Get);
    CALL(Button_Load, &buttons[2], STR(0x5ec424, "deck_c/btn_Load.txt"), ADDR(InputRef_Vtable), mouse_obj, 0, 0);

    FIELD(uint32_t, self, 0x535c) = 0;
    FIELD(uint32_t, self, 0x52d4) = 0xffffd8f1;
    FIELD(uint8_t, self, 0x52d8) = 0;
    VCALL(self + 0x5254, 0x68, 0x1cd, 0x258, 0);

    uint8_t has_saved_deck = 0;
    if (CALL(Save_IsReadOnly) == 0) {
        CALL(Save_Reload);
        /* deck.ydc, built on the allocator byte the prefix string got; passed on to DeckStore_LoadMyDeck by value */
        union {
            String string;
            uint32_t words[4];
        } deck_name;
        deck_name.string.alloc = alloc[1];
        CALL(String_Tidy, &deck_name.string, 0);
        const char *deck_file = (const char *)STR(0x5eb6dc, "deck.ydc");
        uint32_t length = 0;
        while (deck_file[length] != 0) length++;
        if ((uint8_t)CALL(String_Reserve, &deck_name.string, length, 1) != 0) {
            char *text = deck_name.string.text;
            for (uint32_t i = 0; i < length; i++) text[i] = deck_file[i];
            CALL(String_SetLength, &deck_name.string, length);
        }
        store = CALL(DeckFile_GetCurrent);
        loaded = CALL(DeckStore_LoadMyDeck, store,
                      deck_name.words[0], deck_name.words[1], deck_name.words[2], deck_name.words[3]);
        has_saved_deck = (int32_t)loaded > 0;
    }
    FIELD(uint8_t, self, 0x5360) = has_saved_deck;

    CALL(DeckTable_Load, self + 0x536c, 0, 1);
    FIELD(uint32_t, self, 0x6b4) = (uint32_t)(self + 0x536c);
    FIELD(uint8_t, Game_Instance, 0x389) = 0;
    return CALL(Sound_Play, 0x20000003, 0xf);
}
