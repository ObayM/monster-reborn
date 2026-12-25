#include "../types/std.h"

/* releases a reference to a shared object; last owner of a self-referencing wrapper deletes it */
GAME_FN(0x477c30, THISCALL, void, SharedRef_ReleaseString, (SharedRef *self)) {
    SharedRef *next = self->next;
    if (next == NULL) {
        self->obj = NULL;
        return;
    }
    if (next == self) {
        uint8_t *obj = self->obj;
        if (obj != NULL) {
            uint32_t text = FIELD(uint32_t, obj, 4);
            if (text != 0) {
                uint8_t *users = (uint8_t *)(text - 1);
                uint8_t uses = *users;
                if (uses == 0 || uses == 0xff) {
                    CALL(Mem_Free, users);
                } else {
                    *users = (uint8_t)(uses - 1);
                }
            }
            FIELD(uint32_t, obj, 4) = 0;
            FIELD(uint32_t, obj, 8) = 0;
            FIELD(uint32_t, obj, 0xc) = 0;
            CALL(Mem_Free, obj);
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
