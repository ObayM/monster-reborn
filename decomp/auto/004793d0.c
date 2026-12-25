#include "../types/std.h"

/* copy-assign a range of shared-ref elements from [first,last) into dest, linking each new ref into the ring; returns dest end */
GAME_FN(0x4793d0, CDECLCALL, SharedRef *, Vector_AssignRefs, (SharedRef *first, SharedRef *last, SharedRef *dest)) {
    for (; first != last; first++, dest++) {
        if (dest != first) {
            CALL_THIS(((uint32_t *)dest->vtbl)[1], dest);
            if (first->next != NULL) {
                dest->next = first;
                dest->prev = first->prev;
                first->prev->next = dest;
                first->prev = dest;
            }
            dest->obj = first->obj;
        }
    }
    return dest;
}
