#include "../decomp.h"

typedef struct VecElem413950 {
    char flag;      /* 0x00 */
    void *obj;      /* 0x04 */
} VecElem413950;
_Static_assert(offsetof(VecElem413950, obj) == 4 && sizeof(VecElem413950) == 8, "VecElem413950");

/* vector<{flag,obj*}>::erase(first, last): shifts the tail down and deletes the leftover owned objects */
GAME_FN(0x413950, THISCALL, VecElem413950 *, Vec_Erase_413950, (void *self, VecElem413950 *first, VecElem413950 *last)) {
    VecElem413950 *end = FIELD(VecElem413950 *, self, 8);
    VecElem413950 *dst = first;
    VecElem413950 *src = last;
    VecElem413950 *p;

    while (src != end) {
        if (dst != src) {
            void *o = dst->obj;
            if (o == src->obj) {
                dst->flag = src->flag;
                src->flag = 0;
            } else {
                if (dst->flag != 0 && o != NULL) {
                    CALL_THIS(((uint32_t *)*(uint32_t *)o)[0], o, 1);
                }
                dst->flag = src->flag;
                void *n = src->obj;
                src->flag = 0;
                dst->obj = n;
            }
        }
        src++;
        dst++;
    }

    end = FIELD(VecElem413950 *, self, 8);
    for (p = dst; p != end; p++) {
        if (p->flag != 0 && p->obj != NULL) {
            void *o = p->obj;
            CALL_THIS(((uint32_t *)*(uint32_t *)o)[0], o, 1);
        }
    }
    FIELD(VecElem413950 *, self, 8) = dst;
    return first;
}
