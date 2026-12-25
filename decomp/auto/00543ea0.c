#include "../types/game_file.h"

/* shared-pointer style release: unlinks from the ring, destroys and frees the archive when it was the last owner */
GAME_FN(0x543ea0, THISCALL, void, SharedRef_ReleaseArchive, (SharedRef *self)) {
    SharedRef *next = self->next;
    if (next == NULL) {
        self->obj = NULL;
        return;
    }
    if (next == self) {
        Archive *archive = self->obj;
        if (archive != NULL) {
            CALL(Archive_Destruct, archive);
            CALL(Mem_Free, archive);
            self->prev = NULL;
            self->next = NULL;
            self->obj = NULL;
            return;
        }
    } else {
        next->prev = self->prev;
        self->prev->next = self->next;
    }
    self->prev = NULL;
    self->next = NULL;
    self->obj = NULL;
}
