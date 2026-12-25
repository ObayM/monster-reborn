/* Screen layers and the running scene script */
#include "../types/scene_stack.h"
#include "../types/stage.h"
#include "../types/surface.h"
#include "../types/transition.h"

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

GAME_DELETE(0x410450, Stage_DeleteAlt, Stage_DestructAlt)

/* destroys the embedded shared references and owned nested object, then tears down the contained array */
GAME_FN(0x410470, THISCALL, uint32_t, Stage_DestructAlt, (Transition *self)) {
    SharedRef *scenes = &self->scenes;
    SharedRef *next;

    self->vtbl = ADDR(Transition_Vtable);
    scenes->vtbl = ADDR(SceneStackRef_Vtable);

    next = scenes->next;
    if (next != NULL) {
        if (next == scenes) {
            uint8_t *stack = (uint8_t *)scenes->obj;
            if (stack != NULL) {
                while (FIELD(uint32_t, stack, 0x5c) != 0) {
                    CALL(Deque_PopFront, stack + 0x30);
                }

                SharedRef *scene = (SharedRef *)(stack + 0x1c);
                scene->vtbl = ADDR(SceneRef_Vtable);
                CALL(SharedRef_ReleaseScene, scene);
                scene->vtbl = ADDR(BaseRef_Vtable);

                SharedRef *factory = (SharedRef *)(stack + 0x04);
                next = factory->next;
                factory->vtbl = ADDR(SceneFactoryRef_Vtable);

                if (next != NULL) {
                    if (next == factory) {
                        CALL(Mem_Free, factory->obj);
                    } else {
                        next->prev = factory->prev;
                        SharedRef *prev = factory->prev;
                        prev->next = factory->next;
                    }
                    factory->prev = NULL;
                    factory->next = NULL;
                }

                factory->obj = NULL;
                factory->vtbl = ADDR(BaseRef_Vtable);
                CALL(Mem_Free, stack);
            }

            scenes->prev = NULL;
            scenes->next = NULL;
        } else {
            next->prev = scenes->prev;
            SharedRef *prev = scenes->prev;
            prev->next = scenes->next;
            scenes->prev = NULL;
            scenes->next = NULL;
        }
    }

    scenes->obj = NULL;
    scenes->vtbl = ADDR(BaseRef_Vtable);

    CALL(Slide_Destruct, &self->progress);
    return CALL(Array_DestructEach, &self->pictures, 0x10, 4, AT_SharedRef_DestructLayer);
}

GAME_DELETE(0x410620, Stage_Delete, Stage_Destruct)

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

/* returns the lazily created surface of layer slot idx, creating and initializing it at 800x600 on first use */
GAME_FN(0x411750, THISCALL, uint32_t, Stage_GetLayer, (Stage *stage, uint32_t idx)) {
    SharedRef *layer = &stage->layers[idx];
    if (layer->obj != NULL) return (uint32_t)layer->obj;

    Surface *made = (Surface *)CALL(Surface_MakeNew);
    VCALL(layer, 4);
    if (made != NULL) {
        layer->obj = made;
        layer->prev = layer;
        layer->next = layer;
    }
    Surface *surface = (Surface *)layer->obj;
    VCALL(surface, SURFACE_CREATE_CLEARED, 800, 600, 0);
    ((Surface *)layer->obj)->keep_pixels = 1;
    return (uint32_t)layer->obj;
}

/* a deque iterator as the four words the standard library code hands back */
static void set_cursor(DequeCursor *cursor, const uint32_t *words)
{
    cursor->block = (SceneEntry *)(uintptr_t)words[0];
    cursor->block_end = (SceneEntry *)(uintptr_t)words[1];
    cursor->at = (SceneEntry *)(uintptr_t)words[2];
    cursor->map = (SceneEntry **)(uintptr_t)words[3];
}

/* destructor of the scene stack: empties the history, then lets go of the current screen and the factory */
GAME_FN(0x4118f0, THISCALL, void, SceneScript_Destruct, (SceneStack *self)) {
    SceneDeque *history = &self->history;

    while (history->count != 0) {
        SceneEntry *entry = history->first.at;
        history->first.at = entry + 1;
        CALL(SharedRef_DestructScene, entry);

        uint32_t left = history->count - 1;
        history->count = left;
        if (left == 0 || history->first.at == history->first.block_end) {
            SceneEntry **slot = history->first.map;
            history->first.map = slot + 1;
            CALL(Mem_Free, *slot);

            if (history->count == 0) {
                uint32_t iter[4];
                CALL(Deque_ConstructIterator, iter);
                set_cursor(&history->first, iter);
                set_cursor(&history->last, iter);
                CALL(Mem_Free, history->map);
            } else {
                uint32_t iter[4];
                slot = history->first.map;
                CALL(Deque_InitIterator, iter, *slot, slot);
                set_cursor(&history->first, iter);
            }
        }
    }

    SharedRef *scene = &self->current.scene;
    scene->vtbl = ADDR(SceneRef_Vtable);
    SHARED_REF_LEAVE(scene, VCALL(obj, 0x1c, 1))
    scene->vtbl = ADDR(BaseRef_Vtable);

    SharedRef *factory = &self->factory;
    factory->vtbl = ADDR(SceneFactoryRef_Vtable);
    if (factory->next) {
        if (factory->next == factory) {
            CALL(Mem_Free, factory->obj);
        } else {
            factory->next->prev = factory->prev;
            factory->prev->next = factory->next;
        }
        factory->prev = factory->next = NULL;
    }
    factory->obj = NULL;
    factory->vtbl = ADDR(BaseRef_Vtable);
}
