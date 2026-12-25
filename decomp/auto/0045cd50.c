#include "../decomp.h"

typedef struct SharedRef SharedRef;
struct SharedRef {
    uint32_t vtbl;     /* 0x00 */
    void *obj;         /* 0x04 */
    SharedRef *next;   /* 0x08 */
    SharedRef *prev;   /* 0x0c */
};
_Static_assert(offsetof(SharedRef, obj) == 4 && offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 0xc, "SharedRef");

GAME_FN(0x45cd50, THISCALL, void, SharedRef_ReleaseBytes, (SharedRef *self)) {
    SharedRef *puVar1 = self->next;
    self->vtbl = ADDR(SharedBytes_Vtable);
    if (puVar1 != NULL) {
        if (puVar1 == self) {
            CALL(Mem_Free, self->obj);
            self->prev = NULL;
            self->next = NULL;
            self->obj = NULL;
            self->vtbl = ADDR(SharedRef_BaseVtable);
            return;
        }
        puVar1->prev = self->prev;
        self->prev->next = self->next;
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->vtbl = ADDR(SharedRef_BaseVtable);
}
