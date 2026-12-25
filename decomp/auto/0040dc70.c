#include "../decomp.h"

typedef struct SRef40dc70 SRef40dc70;
struct SRef40dc70 {
    uint32_t *vtbl;      /* 0x00 */
    uint32_t *obj;       /* 0x04 */
    SRef40dc70 *next;    /* 0x08 */
    SRef40dc70 *prev;    /* 0x0c */
};

/* assigns a by-value shared ref argument into the ref at this+0x4c and drops the argument */
GAME_FN(0x40dc70, THISCALL, void, ImageList_SetRef, (uint8_t *self, uint32_t a, uint32_t b, uint32_t c, uint32_t d)) {
    SRef40dc70 *tmp = (SRef40dc70 *)STACK_ARGS(uint32_t, 0);   /* the by-value argument */
    SRef40dc70 *dst = (SRef40dc70 *)(self + 0x4c);
    SRef40dc70 *next;
    uint32_t *obj;

    if (dst != tmp) {
        CALL_THIS(dst->vtbl[1], dst);
        next = tmp->next;
        if (next != NULL) {
            dst->next = tmp;
            SRef40dc70 *prev = tmp->prev;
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
    tmp->vtbl = (uint32_t *)ADDR(SharedRef_ImageVtable);

    if (next == NULL)
        return;
    if (next == tmp) {
        if (obj != NULL)
            CALL_THIS(((uint32_t *)*obj)[1], obj, 1);
    } else {
        next->prev = tmp->prev;
        tmp->prev->next = tmp->next;
    }
}
