#include "../decomp.h"

typedef struct SelfObj SelfObj;
struct SelfObj {
    void *vtbl;      /* 0x00 */
    void *ptr;       /* 0x04 */
    uint8_t flag;    /* 0x08 */
};
_Static_assert(offsetof(SelfObj, vtbl) == 0 && offsetof(SelfObj, ptr) == 4 && offsetof(SelfObj, flag) == 8, "SelfObj");

/* releases the optional owned pointer and optionally deletes the object itself */
GAME_FN(0x544040, THISCALL, void *, OwnedArray_DeleteArchiveEntries, (SelfObj *self, uint32_t flags)) {
    void *p = self->ptr;
    self->vtbl = (void *)ADDR(OwnedArray_ArchiveEntryVtable);
    if (p != NULL && self->flag != 0) {
        CALL(Mem_Free, p);
        self->flag = 0;
    }
    self->ptr = NULL;
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
