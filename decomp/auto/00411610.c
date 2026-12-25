#include "../types/stage.h"

/* aligned(1): the links are re-read even if the first store clips them */
typedef uint32_t __attribute__((may_alias, aligned(1))) link_t;

/* takes over the script passed by value, then lets go of the argument */
GAME_FN(0x411610, THISCALL, void, Stage_SetScript, (Stage *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)) {
    /* the four arguments are the SharedRef */
    SharedRef *from = (SharedRef *)STACK_ARGS(uint32_t, 0);
    SharedRef *ref = &self->script;
    uint8_t *scene;
    SharedRef *next;

    if (ref != from) {
        VCALL(ref, 4);
        next = from->next;
        if (next != NULL) {
            ref->next = from;
            SharedRef *prev = from->prev;
            ref->prev = prev;
            prev->next = ref;
            next = from->next;
            from->prev = ref;
        }
        scene = (uint8_t *)from->obj;
        ref->obj = scene;
    } else {
        scene = (uint8_t *)from->obj;
        next = from->next;
    }

    from->vtbl = ADDR(SceneStackRef_Vtable);

    if (next == NULL)
        return;

    if (next != from) {
        FIELD(link_t, next, offsetof(SharedRef, prev)) = FIELD(link_t, from, offsetof(SharedRef, prev));
        FIELD(link_t, FIELD(link_t, from, offsetof(SharedRef, prev)), offsetof(SharedRef, next)) =
            FIELD(link_t, from, offsetof(SharedRef, next));
        return;
    }

    if (scene == NULL)
        return;

    /* that was the last one holding the scene */
    uint8_t *queue = scene + 0x30;
    while (FIELD(uint32_t, queue, 0x2c) != 0)
        CALL(Deque_PopFront, queue);

    SharedRef *scene_ref = (SharedRef *)(scene + 0x1c);
    scene_ref->vtbl = ADDR(SceneRef_Vtable);
    CALL(SharedRef_ReleaseScene, scene_ref);
    scene_ref->vtbl = ADDR(BaseRef_Vtable);

    SharedRef *factory_ref = (SharedRef *)(scene + 4);
    factory_ref->vtbl = ADDR(SceneFactoryRef_Vtable);
    CALL(SurfaceFactoryRef_Release, factory_ref);
    factory_ref->vtbl = ADDR(BaseRef_Vtable);

    CALL(Mem_Free, scene);
}
