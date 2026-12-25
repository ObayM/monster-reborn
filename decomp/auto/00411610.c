#include "../decomp.h"

typedef struct RefNode RefNode;
struct RefNode {
    uint32_t vtbl;   /* 0x00 */
    uint32_t obj;    /* 0x04 */
    uint32_t next;   /* 0x08 */
    uint32_t prev;   /* 0x0c */
};
_Static_assert(offsetof(RefNode, obj) == 4 && offsetof(RefNode, next) == 8 && offsetof(RefNode, prev) == 0xc, "RefNode");

/* assigns a by-value ref node from the argument area into this+0x70, then releases the temporary node */
GAME_FN(0x411610, THISCALL, void, Stage_SetScript, (uint32_t self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)) {
    /* the four arguments are the source node */
    RefNode *s = (RefNode *)STACK_ARGS(uint32_t, 0);
    RefNode *dst = (RefNode *)(uintptr_t)(self + 0x70);
    uint32_t obj;
    uint32_t nxt;

    if (dst != s) {
        CALL_THIS(((uint32_t *)(uintptr_t)dst->vtbl)[1], dst);
        nxt = s->next;
        if (nxt != 0) {
            dst->next = (uint32_t)(uintptr_t)s;
            {
                uint32_t p = s->prev;
                dst->prev = p;
                ((RefNode *)(uintptr_t)p)->next = (uint32_t)(uintptr_t)dst;
            }
            nxt = s->next;
            s->prev = (uint32_t)(uintptr_t)dst;
        }
        obj = s->obj;
        dst->obj = obj;
    } else {
        obj = s->obj;
        nxt = s->next;
    }

    s->vtbl = ADDR(SceneStackRef_Vtable);

    if (nxt == 0) {
        return;
    }

    if (nxt != (uint32_t)(uintptr_t)s) {
        RefNode *n = (RefNode *)(uintptr_t)nxt;
        /* aligned(1): the links are re-read even if the first store clips them */
        typedef uint32_t __attribute__((may_alias, aligned(1))) link_t;
        FIELD(link_t, n, 0xc) = FIELD(link_t, s, 0xc);
        FIELD(link_t, FIELD(link_t, s, 0xc), 0x8) = FIELD(link_t, s, 0x8);
        return;
    }

    if (obj == 0) {
        return;
    }

    {
        uint32_t edi = obj;
        uint32_t p30 = edi + 0x30;
        uint32_t p1c;
        uint32_t p4;

        while (*(uint32_t *)(uintptr_t)(p30 + 0x2c) != 0) {
            CALL(Deque_PopFront, p30);
        }

        p1c = edi + 0x1c;
        *(uint32_t *)(uintptr_t)p1c = ADDR(SceneRef_Vtable);
        CALL(SharedRef_ReleaseScene, p1c);
        *(uint32_t *)(uintptr_t)p1c = ADDR(BaseRef_Vtable);

        p4 = edi + 4;
        *(uint32_t *)(uintptr_t)p4 = ADDR(SceneFactoryRef_Vtable);
        CALL(SurfaceFactoryRef_Release, p4);
        *(uint32_t *)(uintptr_t)p4 = ADDR(BaseRef_Vtable);

        CALL(Mem_Free, edi);
    }
}
