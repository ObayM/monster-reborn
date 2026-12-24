#include "../decomp.h"

typedef struct SRef41c0c0 SRef41c0c0;
struct SRef41c0c0 {
    uint32_t *vtbl;      /* 0x00 */
    uint32_t *obj;       /* 0x04 */
    SRef41c0c0 *next;    /* 0x08 */
    SRef41c0c0 *prev;    /* 0x0c */
};
_Static_assert(offsetof(SRef41c0c0, obj) == 4 && offsetof(SRef41c0c0, next) == 8 && offsetof(SRef41c0c0, prev) == 0xc, "SRef41c0c0");

/* assigns a by-value shared ref argument into the ref at this+4, keeping its stack slot as the temporary */
GAME_FN(0x41c0c0, THISCALL, void, sub_41c0c0, (uint32_t *self, uint32_t a, uint32_t b, uint32_t c, uint32_t d)) {
    SRef41c0c0 *s = (SRef41c0c0 *)((uint8_t *)guest_frame() + 0x14);
    SRef41c0c0 *dst = (SRef41c0c0 *)(self + 1);
    uint32_t next_val;
    uint32_t obj_val;

    CALL_THIS(((uint32_t *)*self)[0x28 / 4], self);

    if (dst != s) {
        CALL_THIS(dst->vtbl[1], dst);

        if (s->next != NULL) {
            SRef41c0c0 *s_prev;
            dst->next = s;
            s_prev = s->prev;
            dst->prev = s_prev;
            s_prev->next = dst;
            next_val = (uint32_t)(uintptr_t)s->next;
            s->prev = dst;
        } else {
            next_val = 0;
        }

        obj_val = (uint32_t)(uintptr_t)s->obj;
        dst->obj = (uint32_t *)(uintptr_t)obj_val;
    } else {
        obj_val = (uint32_t)(uintptr_t)s->obj;
        next_val = (uint32_t)(uintptr_t)s->next;
    }

    s->vtbl = (uint32_t *)0x5daa58;

    if (next_val != 0) {
        if ((SRef41c0c0 *)(uintptr_t)next_val == s) {
            if (obj_val != 0) {
                uint32_t *obj = (uint32_t *)(uintptr_t)obj_val;
                CALL_THIS(((uint32_t *)*obj)[0x24 / 4], obj, 1);
            }
        } else {
            SRef41c0c0 *pnext = (SRef41c0c0 *)(uintptr_t)next_val;
            SRef41c0c0 *prev2;
            SRef41c0c0 *next2;

            pnext->prev = s->prev;
            prev2 = s->prev;
            next2 = s->next;
            prev2->next = next2;
        }
    }
}
