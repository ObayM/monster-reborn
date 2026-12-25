#include "../types/transition.h"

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
