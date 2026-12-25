#include "../types/std.h"

/* vector erase for elements that are SharedRefs: unlinks and destroys [first, last),
 * moves the tail down and pulls the end pointer back; returns first */
GAME_FN(0x477ea0, THISCALL, uint32_t, Vector_EraseRefs, (Vector *self, SharedRef *first, SharedRef *last)) {
    SharedRef *end = (SharedRef *)self->last;
    SharedRef *dst = first;
    SharedRef *src = last;
    if (src != end) {
        do {
            if (dst != src) {
                VCALL(dst, 4);
                if (src->next) {
                    dst->next = src;
                    dst->prev = src->prev;
                    src->prev->next = dst;
                    src->prev = dst;
                }
                dst->obj = src->obj;
            }
            dst++;
            src++;
        } while (src != end);
    }
    end = (SharedRef *)self->last;
    for (SharedRef *p = dst; p != end; p++)
        VCALL(p, 0, 0);
    self->last = (uint8_t *)dst;
    return (uint32_t)first;
}
