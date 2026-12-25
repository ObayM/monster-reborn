#include "../decomp.h"

/* scalar deleting destructor for an object holding an owned pointer */
typedef struct Obj495210 Obj495210;
struct Obj495210 {
    void *vtbl;          /* 0x00 */
    void *owned;         /* 0x04 */
    uint8_t owns_owned;  /* 0x08 */
};
_Static_assert(offsetof(Obj495210, owned) == 4 && offsetof(Obj495210, owns_owned) == 8, "Obj495210");

GAME_FN(0x495210, THISCALL, void *, OwnedArray_DeleteMusic, (Obj495210 *self, uint32_t flags)) {
    void *p = self->owned;
    self->vtbl = (void *)ADDR(OwnedArray_MusicVtable);
    if (p != NULL && self->owns_owned != 0) {
        CALL(Mem_Free, (uint32_t)p);
        self->owns_owned = 0;
    }
    self->owned = NULL;
    if (flags & 1) {
        CALL(Mem_Free, (uint32_t)self);
    }
    return self;
}
