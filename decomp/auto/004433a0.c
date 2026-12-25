#include "../types/std.h"

/* initializes a node and links it into a container list, or clears its links if the list is empty */
GAME_FN(0x4433a0, CDECLCALL, SharedRef *, SharedRef_CopyButton, (SharedRef *self, SharedRef *head)) {
    if (self != NULL) {
        self->vtbl = ADDR(ButtonRef_Vtable);
        if (head->next != NULL) {
            self->next = head;
            self->prev = head->prev;
            head->prev->next = self;
            head->prev = self;
        } else {
            self->next = NULL;
            self->prev = NULL;
        }
        self->obj = head->obj;
    }
    return self;
}
