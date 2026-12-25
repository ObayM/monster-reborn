#include "../types/std.h"

/* tears down a shared reference: the sole owner frees its string, peers just leave the ring */
GAME_FN(0x477b90, THISCALL, void, SharedRef_DestructString, (SharedRef *self)) {
    SharedRef *next = self->next;
    self->vtbl = ADDR(StringRef_Vtable);

    if (next != NULL) {
        if (next == self) {
            String *s = (String *)self->obj;
            if (s != NULL) {
                char *text = s->text;
                if (text != NULL) {
                    uint8_t *users = (uint8_t *)text - 1;
                    uint8_t count = *users;
                    if (count == 0 || count == 0xff) {
                        CALL(Mem_Free, users);
                    } else {
                        *users = (uint8_t)(count - 1);
                    }
                }
                String_Reset(s);
                CALL(Mem_Free, s);
            }
        } else {
            SharedRef *prev = self->prev;
            next->prev = prev;
            prev->next = self->next;
        }

        self->prev = NULL;
        self->next = NULL;
        self->obj = NULL;
        self->vtbl = ADDR(BaseRef_Vtable);
        return;
    }

    self->obj = NULL;
    self->vtbl = ADDR(BaseRef_Vtable);
}
