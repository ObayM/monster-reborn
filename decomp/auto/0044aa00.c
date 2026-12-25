#include "../types/deck_store.h"

/* Lets go of a string's text, written out so the free and the decrement keep their original shape. */
static void ReleaseText(uint8_t *text) {
    if (text) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, (uint32_t)(text - 1));
        } else {
            text[-1] = (uint8_t)(users - 1);
        }
    }
}

/* Loads and checks my deck, makes a starter deck if it can't be read. */
GAME_FN(0x44aa00, THISCALL, uint32_t, DeckStore_LoadMyDeck,
        (DeckStore *self, uint32_t name_alloc, uint8_t *name_text, uint32_t name_length, uint32_t name_room)) {
    uint32_t name[4];
    uint32_t copy[4];
    uint32_t file_name[4];
    int failed = 0;

    name[0] = name_alloc;
    name[1] = (uint32_t)name_text;
    name[2] = name_length;
    name[3] = name_room;

    CALL(String_CopyConstruct, copy, name);
    uint32_t status = CALL(DeckStore_LoadDeck, self, 0, copy[0], copy[1], copy[2], copy[3], 0);

    if (status == 0) {
        uint16_t main_count = Deck_MainCount;
        if (main_count > 80 || main_count < 40 || Deck_SideCount > 15 || Deck_FusionCount > 15)
            failed = 1;
    } else if (status == 0xb) {
        failed = 1;
    } else {
        CALL(Deck_MakeStarter);
        CALL(Deck_RemoveForbidden);
        file_name[0] = name[0] & 0xff;
        file_name[1] = 0;
        file_name[2] = 0;
        file_name[3] = 0;
        CALL(String_AssignSub, file_name, name, 0, String_NoPosition);
        CALL(DeckStore_SaveDeck, self, 0, file_name[0], file_name[1], file_name[2], file_name[3]);
    }

    ReleaseText((uint8_t *)name[1]);
    return failed ? 0xb : 0;
}
