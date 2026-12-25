#include "../decomp.h"

typedef struct SharedRef SharedRef;
struct SharedRef {
    void *vtbl;        /* 0x00 */
    uint8_t *obj;      /* 0x04 */
    SharedRef *next;   /* 0x08 */
    SharedRef *prev;   /* 0x0c */
};
_Static_assert(
    offsetof(SharedRef, vtbl) == 0x00 &&
    offsetof(SharedRef, obj) == 0x04 &&
    offsetof(SharedRef, next) == 0x08 &&
    offsetof(SharedRef, prev) == 0x0c,
    "SharedRef");

/* tears down a shared reference, freeing the owned object or unlinking it from its peers */
GAME_FN(0x477b90, THISCALL, void, SharedRef_DestructString, (SharedRef *self)) {
    SharedRef *next = self->next;
    self->vtbl = (void *)ADDR(SharedRef_StringVtable);

    if (next != NULL) {
        if (next == self) {
            uint8_t *obj = self->obj;
            if (obj != NULL) {
                uint32_t ref = FIELD(uint32_t, obj, 4);
                if (ref != 0) {
                    uint8_t *counter = (uint8_t *)(ref - 1);
                    uint8_t c = *counter;
                    if (c == 0 || c == 0xff) {
                        CALL(Mem_Free, (uint32_t)counter);
                    } else {
                        *counter = (uint8_t)(c - 1);
                    }
                }
                FIELD(uint32_t, obj, 4) = 0;
                FIELD(uint32_t, obj, 8) = 0;
                FIELD(uint32_t, obj, 0xc) = 0;
                CALL(Mem_Free, (uint32_t)obj);
            }
        } else {
            SharedRef *prev = self->prev;
            next->prev = prev;
            prev->next = self->next;
        }

        self->prev = NULL;
        self->next = NULL;
        self->obj = NULL;
        self->vtbl = (void *)ADDR(SharedRef_BaseVtable);
        return;
    }

    self->obj = NULL;
    self->vtbl = (void *)ADDR(SharedRef_BaseVtable);
}
