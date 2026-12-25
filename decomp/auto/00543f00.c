#include "../types/game_file.h"

/* Frees the archive's entry array and releases its path string */
GAME_FN(0x543f00, THISCALL, void, Archive_Destruct, (Archive *self)) {
    self->entries.vtbl = ADDR(OwnedArray_ArchiveEntryVtable);
    uint8_t *data = self->entries.data;
    if (data != NULL && self->entries.owns != 0) {
        CALL(Mem_Free, data);
        self->entries.owns = 0;
    }
    self->entries.data = NULL;

    char *text = self->path.text;
    if (text != NULL) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t count = *users;
        if (count != 0 && count != 0xff) {
            *users = count - 1;
            self->path.text = NULL;
            self->path.length = 0;
            self->path.room = 0;
            return;
        }
        CALL(Mem_Free, users);
    }
    self->path.text = NULL;
    self->path.length = 0;
    self->path.room = 0;
}
