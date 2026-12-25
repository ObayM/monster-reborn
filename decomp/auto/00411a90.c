#include "../decomp.h"

/* Releases a shared reference, unlinking it from its circular list and clearing its held object. */
typedef struct SharedRef {
    uint32_t vtbl; /* 0x00 */
    uint32_t obj;  /* 0x04 */
    uint32_t next; /* 0x08 */
    uint32_t prev; /* 0x0c */
} SharedRef;
_Static_assert(offsetof(SharedRef, vtbl) == 0x00 &&
               offsetof(SharedRef, obj) == 0x04 &&
               offsetof(SharedRef, next) == 0x08 &&
               offsetof(SharedRef, prev) == 0x0c, "SharedRef");

GAME_FN(0x411a90, THISCALL, void, SharedRef_PopScene, (SharedRef *self)) {
    uint32_t next;
    uint32_t prev;
    uint32_t obj;

    self->vtbl = STR(0x5da678, "@'A");
    next = self->next;
    if (next != 0) {
        if (next == (uint32_t)self) {
            obj = self->obj;
            if (obj != 0) {
                CALL_THIS(*(uint32_t *)(*(uint32_t *)obj + 0x1c), (void *)obj, 1);
            }
        } else {
            prev = self->prev;
            *(uint32_t *)(next + 0xc) = prev;
            prev = self->prev;
            next = self->next;
            *(uint32_t *)(prev + 0x8) = next;
        }
        self->prev = 0;
        self->next = 0;
    }
    self->obj = 0;
    self->vtbl = ADDR(SharedRef_BaseVtable);
}
