#include "../types/scene_stack.h"

/* makes the scene for id through the factory, puts it in the current slot and shows it */
GAME_FN(0x55c780, THISCALL, void, SceneStack_Load, (SceneStack *self, int32_t id))
{
    if (id == -1)
        return;

    void *factory = self->factory.obj;
    void *scene = (void *)VCALL(factory, 0, id);

    SharedRef *slot = &self->current.scene;
    VCALL(slot, 4);
    if (scene != NULL) {
        slot->obj = scene;
        slot->prev = slot;
        slot->next = slot;
    }

    void *loaded = self->current.scene.obj;
    FIELD(uint32_t, loaded, 0x4) = (uint32_t)self;
    loaded = self->current.scene.obj;
    VCALL(loaded, 0xc);
    self->current.id = id;
}
