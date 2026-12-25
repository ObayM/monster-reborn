#include "../types/scene_stack.h"

/* makes the scene for id through the factory, puts it in the current slot and shows it */
GAME_FN(0x55c780, THISCALL, void, SceneStack_Load, (SceneStack *self, int32_t id))
{
    if (id == -1)
        return;

    void *factory = self->factory.obj;
    void *scene = (void *)CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, factory, 0), 0), factory, id);

    SharedRef *slot = &self->current.scene;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, slot, 0), 4), slot);
    if (scene != NULL) {
        slot->obj = scene;
        slot->prev = slot;
        slot->next = slot;
    }

    void *loaded = self->current.scene.obj;
    FIELD(uint32_t, loaded, 0x4) = (uint32_t)(uintptr_t)self;
    loaded = self->current.scene.obj;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, loaded, 0), 0xc), loaded);
    self->current.id = id;
}
