#include "../decomp.h"

typedef struct SRef41c0c0 SRef41c0c0;
struct SRef41c0c0 {
    uint32_t *vtbl;      /* 0x00 */
    uint32_t *obj;       /* 0x04 */
    SRef41c0c0 *next;    /* 0x08 */
    SRef41c0c0 *prev;    /* 0x0c */
};
_Static_assert(offsetof(SRef41c0c0, obj) == 4 && offsetof(SRef41c0c0, next) == 8 && offsetof(SRef41c0c0, prev) == 0xc, "SRef41c0c0");

/* calls virtual 0x28 on this, then assigns the by-value shared ref argument into the ref at this+4 */
GAME_FN(0x41c0c0, THISCALL, void, sub_41c0c0, (uint32_t *self, uint32_t a, uint32_t b, uint32_t c, uint32_t d)) {
    SRef41c0c0 s;
    SRef41c0c0 *dst;
    s.vtbl = (uint32_t *)a;
    s.obj = (uint32_t *)b;
    s.next = (SRef41c0c0 *)c;
    s.prev = (SRef41c0c0 *)d;

    CALL_THIS(((uint32_t *)*self)[0x28 / 4], self);
    dst = (SRef41c0c0 *)(self + 1);
    if (dst != &s) {
        CALL_THIS(dst->vtbl[1], dst);
        if (s.next != NULL) {
            dst->next = &s;
            dst->prev = s.prev;
            s.prev->next = dst;
            s.prev = dst;
        }
        dst->obj = s.obj;
    }
    s.vtbl = (uint32_t *)0x5daa58;
    if (s.next != NULL) {
        if (s.next == &s) {
            if (s.obj != NULL) {
                CALL_THIS(((uint32_t *)*s.obj)[0x24 / 4], s.obj, 1);
            }
        } else {
            s.next->prev = s.prev;
            s.prev->next = s.next;
        }
    }
}
