#include "../types/std.h"

/* shared-pointer release on a circular list; the last holder destroys the object */
GAME_FN(0x412530, THISCALL, void, SharedRef_ReleaseSceneStack, (SharedRef *self))
{
    if (self->next == NULL) {
        self->obj = NULL;
        return;
    }
    if (self->next == self) {
        void *obj = self->obj;
        if (obj != NULL) {
            CALL(SceneScript_Destruct, obj);
            CALL(Mem_Free, obj);
            self->prev = NULL;
            self->next = NULL;
            self->obj = NULL;
            return;
        }
    } else {
        self->next->prev = self->prev;
        self->prev->next = self->next;
    }
    self->prev = NULL;
    self->next = NULL;
    self->obj = NULL;
}
