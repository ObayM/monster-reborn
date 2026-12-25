#include "../decomp.h"

/* Registers a stack reference node for the indexed slot and invokes CardView_MoveTo on its object. */
typedef struct RefNode RefNode;
struct RefNode {
    void *vtbl;    /* 0x00 */
    void *obj;     /* 0x04 */
    RefNode *next; /* 0x08 */
    RefNode *prev; /* 0x0c */
};
_Static_assert(offsetof(RefNode, vtbl) == 0 &&
               offsetof(RefNode, obj) == 4 &&
               offsetof(RefNode, next) == 8 &&
               offsetof(RefNode, prev) == 0xc, "RefNode");

GAME_FN(0x41d580, THISCALL, uint32_t, CardViews_MoveInPlace, (uint8_t *self, uint16_t *src)) {
    RefNode local;
    void *obj = NULL;
    uint16_t u;

    local.obj = NULL;
    local.vtbl = (void *)ADDR(SharedRef_CardViewVtable);
    local.prev = NULL;
    local.next = NULL;

    u = *src;
    if ((u & 0x3e) != 0x16) {
        uint32_t idx;
        uint32_t bit;
        uint32_t off;
        RefNode *slot;

        if ((u & 0x3e) < 0x14) {
            uint32_t v = (uint32_t)u;
            idx = ((v >> 6) & 0xff) + ((v >> 1) & 0x1f);
        } else {
            idx = ((uint32_t)u >> 1) & 0x1f;
        }

        bit = (uint32_t)u & 1;
        off = (idx + 70 * bit + 1) << 4;
        slot = (RefNode *)(self + off);

        if (&local != slot) {
            (void)CALL_THIS(GAME_VAR(uint32_t, 0x5da444), &local);
            if (slot->next != NULL) {
                RefNode *prev = slot->prev;
                local.next = slot;
                local.prev = prev;
                prev->next = &local;
                slot->prev = &local;
            }
            obj = slot->obj;
            local.obj = obj;
        }
    }

    (void)CALL(CardView_MoveTo, (uint8_t *)obj, src);
    local.vtbl = (void *)ADDR(SharedRef_CardViewVtable);

    {
        RefNode *next = local.next;
        if (next == NULL) {
            return 0;
        }
        if (next == &local) {
            void *o = local.obj;
            if (o == NULL) {
                return (uint32_t)(uintptr_t)&local;
            }
            return CALL_THIS(((uint32_t *)*(void **)o)[0], o, 1);
        }
        {
            next->prev = local.prev;
            /* both are read again, the store above may have moved them */
            RefNode *prev = *(RefNode *volatile *)&local.prev;
            prev->next = *(RefNode *volatile *)&local.next;
            return (uint32_t)(uintptr_t)prev;
        }
    }
}
