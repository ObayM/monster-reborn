#include "../decomp.h"

/* shared-pointer style ref destructor: resets vtable, releases object if last owner on circular list */
typedef struct SharedRef2 SharedRef2;
struct SharedRef2 {
    uint32_t vtbl;          /* 0x00 */
    uint32_t obj;           /* 0x04 */
    SharedRef2 *next;       /* 0x08 */
    SharedRef2 *prev;       /* 0x0c */
};
_Static_assert(offsetof(SharedRef2, obj) == 4 && offsetof(SharedRef2, next) == 8 && offsetof(SharedRef2, prev) == 0xc, "SharedRef2");

GAME_FN(0x44b240, THISCALL, void, SharedRef_DestructReplayEvent, (SharedRef2 *self)) {
    SharedRef2 *n = self->next;
    self->vtbl = ADDR(SharedRef_ReplayEventVtable);
    if (n != NULL) {
        if (n == self) {
            if (self->obj != 0) {
                CALL(Mem_Free, self->obj);
                self->prev = NULL;
                self->next = NULL;
                self->obj = 0;
                self->vtbl = ADDR(SharedRef_BaseVtable);
                return;
            }
        } else {
            n->prev = self->prev;
            self->prev->next = self->next;
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = 0;
    self->vtbl = ADDR(SharedRef_BaseVtable);
}
