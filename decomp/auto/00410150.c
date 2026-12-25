#include "../types/deck_store.h"
#include "../types/game_file.h"

/* releases the deck's name and the save path, closes the save file, empties buffer and entry list */
GAME_FN(0x410150, THISCALL, void, DeckStore_Destruct, (DeckStore *self)) {
    char *text;
    uint8_t *users;
    uint8_t uses;
    GameFile *save;
    uint8_t *entry;
    uint8_t *entries_end;

    text = self->name.text;
    if (text != NULL) {
        users = (uint8_t *)text - 1;
        uses = *users;
        if (uses == 0 || uses == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(uses - 1);
        }
    }
    self->name.text = NULL;
    self->name.length = 0;
    self->name.room = 0;

    save = (GameFile *)self->save.file;
    save->vtbl = ADDR(SaveFile_Vtable);
    CALL(GameFile_Close, save);

    text = self->save.path.text;
    if (text != NULL) {
        users = (uint8_t *)text - 1;
        uses = *users;
        if (uses == 0 || uses == 0xff) {
            CALL(Mem_Free, users);
        } else {
            *users = (uint8_t)(uses - 1);
        }
    }
    self->save.path.text = NULL;
    self->save.path.length = 0;
    self->save.path.room = 0;
    CALL(GameFile_Destruct, save);

    self->buffer.vtbl = ADDR(Buffer_Vtable);
    CALL(Mem_Free, self->buffer.data);
    self->buffer.data = NULL;
    self->buffer.length = 0;
    self->buffer.room = 0;

    entries_end = self->entries.last;
    for (entry = self->entries.first; entry != entries_end; entry += 0x10) {
        CALL_THIS(**(uint32_t **)entry, entry, 0);
    }
    CALL(Mem_Free, self->entries.first);
    self->entries.first = NULL;
    self->entries.last = NULL;
    self->entries.end = NULL;
}
