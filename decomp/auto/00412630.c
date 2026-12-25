#include "../decomp.h"

typedef struct SharedRef SharedRef;
struct SharedRef {
    uint32_t *vtbl;   /* 0x00 */
    void *obj;        /* 0x04 */
    SharedRef *next;  /* 0x08 */
    SharedRef *prev;  /* 0x0c */
};
_Static_assert(offsetof(SharedRef, vtbl) == 0 && offsetof(SharedRef, obj) == 4 &&
               offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 0xc, "SharedRef");

/* destructor for a shared-reference object; detaches from sharing or deletes its object */
GAME_FN(0x412630, THISCALL, void, SharedRef_DestructGameScreen, (SharedRef *self)) {
    SharedRef *next;

    self->vtbl = (uint32_t *)ADDR(SharedRef_GameScreenVtable);
    next = self->next;
    if (next != NULL) {
        if (next == self) {
            if (self->obj != NULL) {
                void *obj = self->obj;
                uint32_t *vtbl = *(uint32_t **)obj;
                CALL_THIS(vtbl[3], obj, 1);
            }
        } else {
            SharedRef *prev = self->prev;
            next->prev = prev;
            prev = self->prev;
            next = self->next;
            prev->next = next;
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->vtbl = (uint32_t *)ADDR(SharedRef_BaseVtable);
}
