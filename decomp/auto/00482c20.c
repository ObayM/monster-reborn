#include "../types/std.h"

/* destructor of a registry-key shared reference: leaves the ring and frees the shared string it holds */
GAME_FN(0x482c20, THISCALL, void, SharedRef_DestructKey, (SharedRef *self)) {
    SharedRef *next = self->next;
    self->vtbl = ADDR(RegKeyRef_Vtable);
    if (next == NULL) {
        self->obj = NULL;
        self->vtbl = ADDR(BaseRef_Vtable);
        return;
    }
    if (next == self) {
        uint32_t *holder = (uint32_t *)self->obj;
        if (holder != NULL) {
            uint32_t text = holder[2];
            if (text != 0) {
                uint8_t *users = (uint8_t *)(text - 1);
                uint8_t count = *users;
                /* the user count sits in the byte in front of the text */
                if (count == 0 || count == 0xff) {
                    CALL(Mem_Free, users);
                } else {
                    *users = (uint8_t)(count - 1);
                }
            }
            holder[2] = 0;
            holder[3] = 0;
            holder[4] = 0;
            CALL(Mem_Free, holder);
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
