#include "../types/chain_mark.h"

/* The chain mark with the given number over the given card, or a newly created one; bit 0 of the result says a new one was made */
GAME_FN(0x41fd60, THISCALL, uint32_t, ChainMarks_Add,
        (ChainMarks *self, uint32_t player, uint32_t place, uint32_t number)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    SharedRef *entry = (SharedRef *)self->marks.first;
    SharedRef *end = (SharedRef *)self->marks.last;
    while (entry != end) {
        if (((ChainMark *)entry->obj)->number == number)
            return (uint32_t)entry & 0xffffff00u;
        entry++;
    }

    /* the spot of the new mark: face up, on the given player's place */
    *(uint16_t *)(frame + 0x34) = (uint16_t)((((place & 0x1f) | 0xC000) << 1) | (player & 1));

    uint32_t allocated = CALL(Mem_Alloc, 0x1c);
    *(uint32_t *)(frame + 0x30) = allocated;

    ChainMark *created = NULL;
    if (allocated)
        created = (ChainMark *)CALL(ChainMark_Construct, allocated, frame + 0x34, number);

    /* a temporary reference on the frame, to hand to the vector */
    SharedRef *ref = (SharedRef *)(frame + 0x0c);
    ref->obj = NULL;
    ref->vtbl = ADDR(EffectRef_Vtable);
    ref->prev = NULL;
    ref->next = NULL;

    CALL_THIS(EffectRef_Vtable[1], ref);

    if (created) {
        ref->obj = created;
        ref->prev = ref;
        ref->next = ref;
    }

    CALL(Vector_InsertEffectRefs, &self->marks, self->marks.last, 1, ref);

    ref->vtbl = ADDR(EffectRef_Vtable);

    /* let go of the temporary reference again */
    uint32_t released;
    SharedRef *next = ref->next;
    if (next == NULL) {
        released = 0;
    } else if (next == ref) {
        void *obj = ref->obj;
        if (obj == NULL)
            released = (uint32_t)ref;
        else
            released = VCALL((ChainMark *)obj, CHAINMARK_DELETE, 1);
    } else {
        SharedRef *prev = ref->prev;
        next->prev = prev;
        prev = ref->prev;
        SharedRef *following = ref->next;
        prev->next = following;
        released = (uint32_t)prev;
    }

    return (released & 0xffffff00u) | 1u;
}
