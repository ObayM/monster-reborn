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
    RefNode *from = (RefNode *)STACK_ARGS(uint32_t, 0);
    RefNode *dst = (RefNode *)(uintptr_t)(self + 0x70);
    uint32_t obj;
    uint32_t next;

    if (dst != from) {
        CALL_THIS(((uint32_t *)(uintptr_t)dst->vtbl)[1], dst);
        next = from->next;
        if (next != 0) {
            dst->next = (uint32_t)(uintptr_t)from;
            {
                uint32_t prev = from->prev;
                dst->prev = prev;
                ((RefNode *)(uintptr_t)prev)->next = (uint32_t)(uintptr_t)dst;
            }
            next = from->next;
            from->prev = (uint32_t)(uintptr_t)dst;
        }
        obj = from->obj;
        dst->obj = obj;
    } else {
        obj = from->obj;
        next = from->next;
    }

    from->vtbl = ADDR(SceneStackRef_Vtable);

    if (next == 0) {
        return;
    }

    if (next != (uint32_t)(uintptr_t)from) {
        RefNode *n = (RefNode *)(uintptr_t)next;
        /* aligned(1): the links are re-read even if the first store clips them */
        typedef uint32_t __attribute__((may_alias, aligned(1))) link_t;
        FIELD(link_t, n, 0xc) = FIELD(link_t, from, 0xc);
        FIELD(link_t, FIELD(link_t, from, 0xc), 0x8) = FIELD(link_t, from, 0x8);
        return;
    }

    if (obj == 0) {
        return;
    }

    {
        /* the node was the only holder: tear down the scene it points at */
        uint32_t scene = obj;
        uint32_t queue = scene + 0x30;
        uint32_t scene_ref;
        uint32_t factory_ref;

        while (*(uint32_t *)(uintptr_t)(queue + 0x2c) != 0) {
            CALL(Deque_PopFront, queue);
        }

        scene_ref = scene + 0x1c;
        *(uint32_t *)(uintptr_t)scene_ref = ADDR(SceneRef_Vtable);
        CALL(SharedRef_ReleaseScene, scene_ref);
        *(uint32_t *)(uintptr_t)scene_ref = ADDR(BaseRef_Vtable);

        factory_ref = scene + 4;
        *(uint32_t *)(uintptr_t)factory_ref = ADDR(SceneFactoryRef_Vtable);
        CALL(SurfaceFactoryRef_Release, factory_ref);
        *(uint32_t *)(uintptr_t)factory_ref = ADDR(BaseRef_Vtable);

        CALL(Mem_Free, scene);
    }
}
