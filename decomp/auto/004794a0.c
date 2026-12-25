#include "../types/std.h"

/* assigns a range of shared-ref elements backwards: each destination node is destroyed in place,
 * then becomes a copy of the matching source node, sharing its ring and object */
GAME_FN(0x4794a0, CDECLCALL, SharedRef *, Vector_AssignRefsBackward, (SharedRef *src_first, SharedRef *src_last, SharedRef *dst_last)) {
    SharedRef *src = src_last;
    SharedRef *dst = dst_last;

    if (src_first == src_last) {
        return dst_last;
    }

    do {
        --src;
        --dst;
        if (src == dst) {
            continue;
        }
        VCALL(dst, 4);
        if (src->next != NULL) {
            dst->next = src;
            dst->prev = src->prev;
            src->prev->next = dst;
            src->prev = dst;
        }
        dst->obj = src->obj;
    } while (src != src_first);

    return dst;
}
