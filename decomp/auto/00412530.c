#include "../decomp.h"

/* shared-pointer release on a circular list; last holder destroys the object (dtor call then free) */
typedef struct SharedRef_412530 SharedRef_412530;
struct SharedRef_412530 {
    uint32_t pad0;              /* 0x00 */
    void *obj;                  /* 0x04 */
    SharedRef_412530 *next;     /* 0x08 */
    SharedRef_412530 *prev;     /* 0x0c */
};
_Static_assert(offsetof(SharedRef_412530, obj) == 4 && offsetof(SharedRef_412530, next) == 8 && offsetof(SharedRef_412530, prev) == 0xc, "SharedRef_412530");

GAME_FN(0x412530, THISCALL, void, SharedRef_ReleaseSceneStack, (SharedRef_412530 *self)) {
    if (self->next == NULL) {
        self->obj = NULL;
        return;
    }
    if (self->next == self) {
        void *o = self->obj;
        if (o != NULL) {
            CALL(SceneScript_Destruct, o);
            CALL(Mem_Free, o);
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
