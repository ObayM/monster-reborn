#include "../types/std.h"

/* for each node in [first,last) other than ref: call its vtable[1], link it into ref's ring before ref if
 * ref is linked, and copy ref's object */
GAME_FN(0x5444c0, CDECLCALL, void, SharedRef_FillRange, (SharedRef *first, SharedRef *last, SharedRef *ref)) {
    for (; first != last; first++) {
        if (first == ref)
            continue;

        VCALL(first, 0x4);
        if (ref->next != NULL) {
            first->next = ref;
            first->prev = ref->prev;
            ref->prev->next = first;
            ref->prev = first;
        }
        first->obj = ref->obj;
    }
}
