#include "../types/list_screen.h"

/* makes ref an empty shared reference, vtable and all fields cleared */
static void Ref_MakeEmpty(SharedRef *ref)
{
    ref->obj = NULL;
    ref->prev = NULL;
    ref->next = NULL;
    ref->vtbl = (uint32_t)ADDR(StringRef_Vtable);
}

/* returns a shared reference to the name of the list row under the pointer, or an empty one */
GAME_FN(0x471200, THISCALL, uint32_t, ListScreen_GetPointedName, (ListScreen *self, SharedRef *ref)) {
    if (CALL(ListScreen_HitTest, self) != 0) {
        Ref_MakeEmpty(ref);
        return (uint32_t)ref;
    }

    int32_t row = CALL(ListScreen_RowAtPointer, self);
    SharedRef *names = (SharedRef *)self->names.first;
    int32_t count = 0;
    if (names) count = (int32_t)(self->names.last - self->names.first) >> 4;

    if (count <= row) {
        Ref_MakeEmpty(ref);
        return (uint32_t)ref;
    }

    SharedRef *elem = &names[row];
    ref->vtbl = (uint32_t)ADDR(StringRef_Vtable);

    if (elem->next) {
        ref->next = elem;
        ref->prev = elem->prev;
        elem->prev->next = ref;
        elem->prev = ref;
    } else {
        ref->next = NULL;
        ref->prev = NULL;
    }
    ref->obj = elem->obj;
    return (uint32_t)ref;
}
