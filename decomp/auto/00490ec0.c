#include "../types/music.h"

/* moves the by-value reference in the arguments {vtable, object, next, prev} into the member, then destroys it */
GAME_FN(0x490ec0, THISCALL, void, Music_SetFactory,
        (void *self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4))
{
    SharedRef *ref = STACK_ARGS(SharedRef, 0);
    /* the vtordisp displacement for the secondary base sits at this-4 */
    Music *object = (Music *)((uint8_t *)self - FIELD(uint32_t, self, -4) - 0x6c);
    SharedRef *node = &object->factory;
    SharedRef *next, *obj;

    if (node != ref) {
        VCALL(node, 4);

        next = ref->next;
        if (next != 0) {
            node->next = ref;
            SharedRef *prev = ref->prev;
            node->prev = prev;
            prev->next = node;
            next = ref->next;
            ref->prev = node;
        }
        obj = ref->obj;
        node->obj = obj;
    } else {
        obj = ref->obj;
        next = ref->next;
    }

    ref->vtbl = ADDR(AudioFactoryRef_Vtable);
    if (next == 0)
        return;
    if (next == ref) {
        if (obj != 0)
            VCALL(obj, 0, 1);
        return;
    }
    next->prev = ref->prev;
    ref->prev->next = ref->next;
}
