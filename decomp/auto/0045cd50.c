#include "../types/std.h"

GAME_FN(0x45cd50, THISCALL, void, SharedRef_ReleaseBytes, (SharedRef *self)) {
    SharedRef *next = self->next;
    self->vtbl = ADDR(SharedBytes_Vtable);
    if (next != NULL) {
        if (next == self) {
            CALL(Mem_Free, self->obj);
            self->prev = NULL;
            self->next = NULL;
            self->obj = NULL;
            self->vtbl = ADDR(BaseRef_Vtable);
            return;
        }
        next->prev = self->prev;
        self->prev->next = self->next;
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->vtbl = ADDR(BaseRef_Vtable);
}
