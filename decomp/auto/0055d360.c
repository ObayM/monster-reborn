#include "../types/scene_stack.h"

/* copy constructor of a screen entry: the new reference joins the owner's ring of ones sharing the object */
GAME_FN(0x55d360, THISCALL, void, SceneEntry_CopyConstruct, (SceneEntry *self, SceneEntry *owner)) {
    self->scene.vtbl = ADDR(SceneRef_Vtable);
    if (owner->scene.next != NULL) {
        self->scene.next = &owner->scene;
        self->scene.prev = owner->scene.prev;
        owner->scene.prev->next = &self->scene;
        owner->scene.prev = &self->scene;
    } else {
        self->scene.next = NULL;
        self->scene.prev = NULL;
    }
    self->scene.obj = owner->scene.obj;
    self->id = owner->id;
}
