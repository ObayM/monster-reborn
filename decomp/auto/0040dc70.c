#include "../types/image_list.h"

/* assigns a by-value shared ref argument into the ref at this+0x4c and drops the argument */
GAME_FN(0x40dc70, THISCALL, void, ImageList_SetRef, (ImageList *self, uint32_t a, uint32_t b, uint32_t c, uint32_t d)) {
    SharedRef *src = STACK_ARGS(SharedRef, 0);   /* the by-value argument */
    SharedRef *ref = &self->ref;
    SharedRef *next;
    uint32_t *obj;

    if (ref != src) {
        CALL_THIS(*(uint32_t *)(ref->vtbl + 4), ref);   /* let go of the object ref holds */
        next = src->next;
        if (next != NULL) {
            ref->next = src;
            SharedRef *prev = src->prev;
            ref->prev = prev;
            prev->next = ref;
            next = src->next;   /* re-read: linking into the ring changed src->next */
            src->prev = ref;
        }
        obj = src->obj;
        ref->obj = obj;
    } else {
        obj = src->obj;
        next = src->next;
    }
    src->vtbl = ADDR(ImageRef_Vtable);

    if (next == NULL)
        return;
    if (next == src) {
        if (obj != NULL)
            CALL_THIS(*(uint32_t *)(*obj + 4), obj, 1);
    } else {
        SharedRef *prev = src->prev;
        next->prev = prev;
        prev->next = src->next;   /* re-read: the store above may alias it */
    }
}
