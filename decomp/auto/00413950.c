#include "../types/image_list.h"

/* vector<OwnedPtr>::erase(first, last): shifts the tail down and frees the displaced owned objects */
GAME_FN(0x413950, THISCALL, OwnedPtr *, OwnVec_Erase, (Vector *self, OwnedPtr *first, OwnedPtr *last)) {
    OwnedPtr *tail = (OwnedPtr *)self->last;
    OwnedPtr *dst = first;
    OwnedPtr *src = last;

    while (src != tail) {
        if (dst != src) {
            if (dst->ptr == src->ptr) {
                dst->owns = src->owns;
                src->owns = 0;
            } else {
                if (dst->owns != 0 && dst->ptr != NULL) {
                    void *obj = dst->ptr;
                    CALL_THIS(((uint32_t *)*(uint32_t *)obj)[0], obj, 1);
                }
                dst->owns = src->owns;
                src->owns = 0;
                dst->ptr = src->ptr;
            }
        }
        src++;
        dst++;
    }

    tail = (OwnedPtr *)self->last;
    for (OwnedPtr *p = dst; p != tail; p++) {
        if (p->owns != 0 && p->ptr != NULL) {
            void *obj = p->ptr;
            CALL_THIS(((uint32_t *)*(uint32_t *)obj)[0], obj, 1);
        }
    }
    self->last = (uint8_t *)dst;
    return first;
}
