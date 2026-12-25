#include "../types/std.h"

/* releases a shared reference and resets the object's vtable to the base class */
GAME_FN(0x495190, THISCALL, void, SharedRef_DestructMusicData, (SharedRef *self)) {
    self->vtbl = ADDR(MusicDataRef_Vtable);
    if (self->next != NULL) {
        if (self->next == self) {
            if (self->obj != NULL) {
                CALL_THIS(*(uint32_t *)*(void **)self->obj, self->obj, 1);
            }
        } else {
            self->next->prev = self->prev;
            self->prev->next = self->next;
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->vtbl = ADDR(BaseRef_Vtable);
}
