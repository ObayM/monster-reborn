#include "../decomp.h"

/* moves the by-value reference in the arguments {vtable, object, next, prev} into the member, then destroys it */
GAME_FN(0x490ec0, THISCALL, void, Music_SetFactory,
        (void *self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4))
{
    uint32_t *ref = STACK_ARGS(uint32_t, 0);
    uint32_t node = (uint32_t)self - *(uint32_t *)((uint8_t *)self - 4) - 0x4c;
    uint32_t obj, next;

    if (node != (uint32_t)ref) {
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, node, 0), 4), node);

        next = ref[2];
        if (next != 0) {
            FIELD(uint32_t, node, 8) = (uint32_t)ref;
            uint32_t prev = ref[3];
            FIELD(uint32_t, node, 0xc) = prev;
            FIELD(uint32_t, prev, 8) = node;
            next = ref[2];
            ref[3] = node;
        }
        obj = ref[1];
        FIELD(uint32_t, node, 4) = obj;
    } else {
        obj = ref[1];
        next = ref[2];
    }

    ref[0] = ADDR(SharedRef_AudioFactoryVtable);
    if (next == 0)
        return;
    if (next == (uint32_t)ref) {
        if (obj != 0)
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0), obj, 1);
        return;
    }
    FIELD(uint32_t, next, 0xc) = ref[3];
    FIELD(uint32_t, ref[3], 8) = ref[2];
}
