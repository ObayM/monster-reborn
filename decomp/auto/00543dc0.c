#include "../decomp.h"

/* destructor-like cleanup: resets the vtable pointer and releases an owned object via a method on this */
typedef struct ObjHolder ObjHolder;
struct ObjHolder {
    uint32_t vtbl;   /* 0x00 */
    uint32_t obj;    /* 0x04 */
    uint8_t  owned;  /* 0x08 */
};
_Static_assert(offsetof(ObjHolder, obj) == 4 && offsetof(ObjHolder, owned) == 8, "ObjHolder");

GAME_FN(0x543dc0, THISCALL, uint32_t, OwnedArray_DestructArchiveEntries, (ObjHolder *self)) {
    uint32_t eax = self->obj;
    self->vtbl = ADDR(OwnedArray_ArchiveEntryVtable);
    if (eax != 0 && self->owned != 0) {
        eax = CALL_THIS(AT_Mem_Free, self, eax);
        self->owned = 0;
    }
    self->obj = 0;
    return eax;
}
