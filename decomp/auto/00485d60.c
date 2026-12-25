#include "../types/direct_input.h"
#include "../types/lan_screen.h"
#include "../types/surface.h"

/* frees the games on the network list and everything else the screen holds, then installs the base Screen vtable */
static void ReleaseRefStr_485d60(uint32_t text)
{
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *users = (uint8_t)(count - 1);
        }
    }
}

GAME_FN(0x485d60, THISCALL, void, LanScreen_Destruct, (LanScreen *screen)) {
    Vector *games = &screen->games;
    uint32_t entry = (uint32_t)games->first;
    uint32_t end = (uint32_t)games->last;
    while (entry != end) {
        uint32_t vtbl = *(uint32_t *)entry;
        CALL_THIS(*(uint32_t *)vtbl, entry, 0);
        entry += 0x10;
    }
    CALL(Mem_Free, games->first);
    games->first = NULL;
    games->last = NULL;
    games->end = NULL;

    CALL(Pad_Destruct, &FIELD(Pad, screen, 0x9d8));
    CALL(DirectKeyboard_Destruct, &FIELD(DirectKeyboard, screen, 0x7c4));
    CALL(KeyBindings_Destruct, (uint8_t *)screen + 0x1f8);

    FIELD(Surface, screen, 0x11c).vtbl = ADDR(TextLayoutRef_BaseVtable) + 0x30;
    CALL(Font_Destruct, (uint8_t *)screen + 0x19c);
    CALL(Surface_Destruct, &FIELD(Surface, screen, 0x11c));
    CALL(Vector_Free, &FIELD(Vector, screen, 0x10c));
    CALL(String_Tidy, &FIELD(String, screen, 0xf4), 1);

    ReleaseRefStr_485d60((uint32_t)screen->host_name.text);
    String_Reset(&screen->host_name);
    ReleaseRefStr_485d60((uint32_t)screen->player_name.text);
    String_Reset(&screen->player_name);

    CALL(String_Tidy, &screen->pictures.name, 1);
    screen->pictures.list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(ImageList_Vtable[5], &screen->pictures.list, 0x7fffffff);
    CALL(OwnVec_DeleteAll, &screen->pictures.list.images);
    CALL(OwnVec_Clear, &screen->pictures.list.images);
    CALL(AssetList_Destruct, &screen->pictures.list);
    screen->vtbl = ADDR(Screen_BaseVtable);
}
