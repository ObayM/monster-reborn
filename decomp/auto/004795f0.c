#include "../types/std.h"

/* copies a shared reference to the same object and links it into the ring headed by `ring`
 * (left unlinked when the ring's next is NULL) */
GAME_FN(0x4795f0, CDECLCALL, uint32_t, SharedRef_CopyString, (SharedRef *ref, SharedRef *ring)) {
    if (ref == NULL)
        return 0;

    ref->vtbl = ADDR(StringRef_Vtable);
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
    return (uint32_t)ref;
}
