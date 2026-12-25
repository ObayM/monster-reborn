#include "../types/scene_stack.h"
#include "../types/stage.h"

/* destructor: empties the scene stack, drops the script reference, then releases each layer */
GAME_FN(0x410320, THISCALL, uint32_t, Stage_Destruct, (Stage *self)) {
    self->vtbl = ADDR(Transition_Vtable);

    SharedRef *script = &self->script;
    script->vtbl = ADDR(SceneStackRef_Vtable);
    SharedRef *next = script->next;
    if (next != NULL) {
        if (script == next) {
            SceneStack *stack = (SceneStack *)script->obj;
            if (stack != NULL) {
                while (CALL(SceneStack_GetSceneId, &stack->history) != 0) {
                    CALL(Deque_PopFront, &stack->history);
                }
                stack->current.scene.vtbl = ADDR(SceneRef_Vtable);
                CALL(SharedRef_ReleaseScene, &stack->current.scene);
                stack->current.scene.vtbl = ADDR(BaseRef_Vtable);
                stack->factory.vtbl = ADDR(SceneFactoryRef_Vtable);
                CALL(SurfaceFactoryRef_Release, &stack->factory);
                stack->factory.vtbl = ADDR(BaseRef_Vtable);
                CALL(Mem_Free, stack);
            }
        } else {
            SharedRef *prev = script->prev;
            next->prev = prev;
            prev->next = next;
        }
        script->prev = NULL;
        script->next = NULL;
    }
    script->obj = NULL;
    script->vtbl = ADDR(BaseRef_Vtable);

    CALL(Slide_Destruct, (uint8_t *)self + 0x48);
    return CALL(Array_DestructEach, self->layers, 0x10, 4, AT_SharedRef_DestructLayer);
}
