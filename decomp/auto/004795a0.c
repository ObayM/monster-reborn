#include "../types/std.h"

/* copies a shared reference to the same object and links it into the ring headed by `ring`
 * (left unlinked when the ring's next is NULL) */
GAME_FN(0x4795a0, CDECLCALL, SharedRef *, SharedRef_CopyNumber, (SharedRef *ref, SharedRef *ring)) {
    if (ref == NULL)
        return NULL;

    ref->vtbl = ADDR(NumberRef_Vtable);
    if (ring->next != NULL) {
        ref->next = ring;
        ref->prev = ring->prev;
        ring->prev->next = ref;
        ring->prev = ref;
    } else {
        ref->next = NULL;
        ref->prev = NULL;
    }
    ref->obj = ring->obj;
    return ref;
}
