/* Save file and deck store */
#include "../types/deck_store.h"
#include "../types/game_file.h"

/* constructor: base init, clears fields, sets vtable, stores this in global singleton pointer */
GAME_FN(0x410060, THISCALL, uint32_t, SaveFile_Construct, (SaveFile *self)) {
    CALL(GameFile_Construct, self);
    self->needs_reset = 0;
    self->unknown_31[0] = 0;
    /* the empty allocator byte, whatever the caller's stack held there */
    self->path.alloc = (uint8_t)((uint32_t)self >> 24);
    String_Reset(&self->path);
    *(uint32_t *)self = ADDR(SaveFile_Vtable);
    SaveFile_Instance = self;
    return (uint32_t)self;
}

/* destructor: resets the vtable, releases the path string's shared text and runs base cleanup */
GAME_FN(0x4100a0, THISCALL, uint32_t, SaveFile_Destruct, (SaveFile *self)) {
    *(uint32_t *)self = ADDR(SaveFile_Vtable);
    CALL(GameFile_Close, self);

    char *text = self->path.text;
    if (text) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
        }
    }

    self->path.text = NULL;
    self->path.length = 0;
    self->path.room = 0;

    return CALL(GameFile_Destruct, self);
}

GAME_DELETE(0x410130, SaveFile_Delete, SaveFile_Destruct)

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

/* clears the trailing fields, runs the buffer, then destroys every deck entry and empties the vector */
GAME_FN(0x410270, THISCALL, void, DeckStore_Reset, (DeckStore *self)) {
    self->unknown_88 = 0;
    self->unknown_8c = 0;
    CALL(ByteBuffer_BeginWrite, &self->buffer);
    uint8_t *end = self->entries.last;
    uint8_t *begin = self->entries.first;
    for (uint8_t *p = begin; p != end; p += 0x10) {
        CALL_THIS(FIELD(uint32_t, FIELD(uint8_t *, p, 0), 0), p, 0);
    }
    self->entries.last = begin;
}

/* destructor: restores the base vtable and unregisters the window message handler */
GAME_FN(0x4102f0, THISCALL, uint32_t, Keyboard_Destruct, (void *self)) {
    *(uint32_t *)self = ADDR(Keyboard_Vtable);
    return CALL(WindowHandlers_RemoveForCurrentThread, (uint32_t)self);
}
