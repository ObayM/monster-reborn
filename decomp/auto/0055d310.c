#include "../types/scene_stack.h"

/* Copies a scene entry, making the copy share the source's scene object by joining its ring of users */
GAME_FN(0x55d310, CDECLCALL, uint32_t, SceneEntry_Copy, (SceneEntry *out, SceneEntry *source))
{
    if (out != 0) {
        out->scene.vtbl = ADDR(SceneRef_Vtable);
        if (source->scene.next != NULL) {
            out->scene.next = (SharedRef *)source;
            out->scene.prev = source->scene.prev;
            source->scene.prev->next = (SharedRef *)out;
            source->scene.prev = (SharedRef *)out;
        } else {
            out->scene.next = NULL;
            out->scene.prev = NULL;
        }
        out->scene.obj = source->scene.obj;
        out->id = source->id;
    }
    return (uint32_t)out;
}
