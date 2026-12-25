#include "../decomp.h"

typedef struct SRef41c0c0 SRef41c0c0;
struct SRef41c0c0 {
    uint32_t *vtbl;      /* 0x00 */
    uint32_t *obj;       /* 0x04 */
    SRef41c0c0 *next;    /* 0x08 */
    SRef41c0c0 *prev;    /* 0x0c */
};

/* assigns a by-value shared ref argument into the ref at this+4, keeping its stack slot as the temporary */
GAME_FN(0x41c0c0, THISCALL, void, Control_SetMouse, (uint32_t *self, uint32_t a, uint32_t b, uint32_t c, uint32_t d)) {
    SRef41c0c0 *tmp = (SRef41c0c0 *)STACK_ARGS(uint32_t, 0);   /* the by-value argument */
    SRef41c0c0 *dst = (SRef41c0c0 *)(self + 1);
    SRef41c0c0 *next;
    uint32_t *obj;

    CALL_THIS(((uint32_t *)*self)[0x28 / 4], self);

    if (dst != tmp) {
        CALL_THIS(dst->vtbl[1], dst);
        next = tmp->next;
        if (next != NULL) {
            dst->next = tmp;
            SRef41c0c0 *prev = tmp->prev;
            dst->prev = prev;
            prev->next = dst;
            next = tmp->next;
            tmp->prev = dst;
        }
        obj = tmp->obj;
        dst->obj = obj;
    } else {
        obj = tmp->obj;
        next = tmp->next;
    }
    tmp->vtbl = (uint32_t *)ADDR(SharedRef_MouseVtable);

    if (next == NULL)
        return;
    if (next == tmp) {
        if (obj != NULL)
            CALL_THIS(((uint32_t *)*obj)[0x24 / 4], obj, 1);
    } else {
        next->prev = tmp->prev;
        tmp->prev->next = tmp->next;
    }
}
