#include "../types/scene_stack.h"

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
