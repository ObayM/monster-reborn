#include "../decomp.h"

typedef struct ObjVtblRef {
    uint32_t vtbl;   /* 0x00 */
    uint32_t obj;    /* 0x04  owned object; its first dword is the dispatch table/object used as ECX */
} ObjVtblRef;
_Static_assert(offsetof(ObjVtblRef, vtbl) == 0 && offsetof(ObjVtblRef, obj) == 4, "ObjVtblRef");

/* resets the vtable, calls the owned object's slot 2 with ECX=[obj] and obj as the stack argument, clears obj, then notifies the thread manager */
GAME_FN(0x54bc40, THISCALL, uint32_t, MovieStream_Destruct, (ObjVtblRef *self)) {
    uint32_t obj = self->obj;
    self->vtbl = ADDR(MovieStream_Vtable);
    if (obj != 0) {
        uint32_t vtbl = *(volatile uint32_t *)(uintptr_t)obj;
        CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 8), (void *)(uintptr_t)vtbl, obj);
        self->obj = 0;
    }
    return CALL(Com_ReleaseThread);
}
