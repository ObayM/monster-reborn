#include "../types/game_file.h"

/* destructor of a shared Archive ref: unlinks from the ring, destroys and frees the archive when it was the last owner */
GAME_FN(0x543df0, THISCALL, void, SharedRef_DestructArchive, (SharedRef *self)) {
    SharedRef *next = self->next;
    self->vtbl = ADDR(ArchiveRef_Vtable);
    if (next == NULL) {
        self->obj = NULL;
        self->vtbl = ADDR(BaseRef_Vtable);
        return;
    }
    if (next == self) {
        Archive *archive = (Archive *)self->obj;
        if (archive != NULL) {
            void *data;
            archive->entries.vtbl = ADDR(OwnedArray_ArchiveEntryVtable);
            data = archive->entries.data;
            if (data != NULL && archive->entries.owns != 0) {
                CALL(Mem_Free, data);
                archive->entries.owns = 0;
            }
            archive->entries.data = NULL;
            {
                uint8_t *text = (uint8_t *)archive->path.text;
                if (text != NULL) {
                    uint8_t users = text[-1];
                    if (users == 0 || users == 0xff) {
                        CALL(Mem_Free, text - 1);
                    } else {
                        text[-1] = (uint8_t)(users - 1);
                    }
                }
            }
            archive->path.text = NULL;
            archive->path.length = 0;
            archive->path.room = 0;
            CALL(Mem_Free, archive);
        }
    } else {
        next->prev = self->prev;
        self->prev->next = self->next;
    }
    self->prev = NULL;
    self->next = NULL;
    self->obj = NULL;
    self->vtbl = ADDR(BaseRef_Vtable);
}
