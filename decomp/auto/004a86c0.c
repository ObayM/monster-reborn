#include "../types/rect_list.h"

/* takes the array off its ring, the last one there frees the data */
static inline void LeaveArray(SharedArray *array, uint32_t vtable) {
    array->vtbl = vtable;
    SharedArray *next = array->next;
    if (next != 0) {
        if (next == array) {
            CALL(Mem_Free, array->data);
        } else {
            next->prev = array->prev;
            array->prev->next = array->next;
        }
        array->prev = 0;
        array->next = 0;
    }
    array->data = 0;
    array->count = 0;
    array->vtbl = ADDR(PacketBase_Vtable);
}

/* Destroys the rectangle refs and frees the vector, then both arrays. */
GAME_FN(0x4a86c0, THISCALL, void, RectList_Destruct, (RectList *self)) {
    self->vtbl = ADDR(RectList_Vtable);
    SharedRef *end = (SharedRef *)self->rects.last;
    for (SharedRef *ref = (SharedRef *)self->rects.first; ref != end; ref++)
        VCALL(ref, 0, 0);
    CALL(Mem_Free, self->rects.first);
    self->rects.first = 0;
    self->rects.last = 0;
    self->rects.end = 0;

    LeaveArray(&self->scores, ADDR(ScoreArray_Vtable));
    LeaveArray(&self->work, ADDR(RectArray_Vtable));
}
