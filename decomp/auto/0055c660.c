#include "../types/scene_stack.h"

/* frees the history deque: destroys each entry's scene ref, then releases each block and the map */
GAME_FN(0x55c660, THISCALL, void, SceneStack_ClearHistory, (SceneDeque *history))
{
    while (history->count != 0) {
        SceneEntry *entry = history->first.at;
        history->first.at = entry + 1;

        /* let go of the entry's scene: unlink it from the ring of refs, or destroy it if this was the last ref */
        entry->scene.vtbl = ADDR(SceneRef_Vtable);
        SharedRef *next = entry->scene.next;
        if (next != NULL) {
            if (next != &entry->scene) {
                SharedRef *prev = entry->scene.prev;
                next->prev = prev;
                prev->next = entry->scene.next;
            } else {
                void *scene = entry->scene.obj;
                if (scene != NULL)
                    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, scene, 0), 0x1c), scene, 1);
            }
            entry->scene.prev = NULL;
            entry->scene.next = NULL;
        }
        entry->scene.obj = NULL;
        entry->scene.vtbl = ADDR(BaseRef_Vtable);

        history->count--;
        if (history->count == 0 || history->first.at == history->first.block_end) {
            SceneEntry **slot = history->first.map;
            history->first.map = slot + 1;
            CALL(Mem_Free, *slot);

            if (history->count == 0) {
                history->first.block = NULL;
                history->first.block_end = NULL;
                history->first.at = NULL;
                history->first.map = NULL;
                history->last.block = NULL;
                history->last.block_end = NULL;
                history->last.at = NULL;
                history->last.map = NULL;
                CALL(Mem_Free, history->map);
            } else {
                SceneEntry **next_slot = history->first.map;
                SceneEntry *block = *next_slot;
                history->first.block = block;
                history->first.block_end = (SceneEntry *)((uint8_t *)block + 0xff0);
                history->first.at = block;
                history->first.map = next_slot;
            }
        }
    }
}
