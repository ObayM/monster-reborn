#include "../decomp.h"

/* shared-pointer style ref destructor: sets vtable, releases the object if last sharer, else unlinks from circular list */
typedef struct SharedRef54 SharedRef54;
struct SharedRef54 {
    void *vtbl;             /* 0x00 */
    uint32_t obj;           /* 0x04 */
    SharedRef54 *next;      /* 0x08 */
    SharedRef54 *prev;      /* 0x0c */
};
_Static_assert(offsetof(SharedRef54, obj) == 4 && offsetof(SharedRef54, next) == 8 && offsetof(SharedRef54, prev) == 0xc, "SharedRef54");

GAME_FN(0x54daa0, THISCALL, void, SurfaceFactoryRef_Destruct, (SharedRef54 *self)) {
    SharedRef54 *n = self->next;
    FIELD(uint32_t, self, 0) = ADDR(SurfaceFactoryRef_Vtable);
    if (n != NULL) {
        if (n == self) {
            CALL(Mem_Free, self->obj);
            self->prev = NULL;
            self->next = NULL;
            self->obj = 0;
            FIELD(uint32_t, self, 0) = ADDR(SharedRef_BaseVtable);
            return;
        }
        n->prev = self->prev;
        self->prev->next = self->next;
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = 0;
    FIELD(uint32_t, self, 0) = ADDR(SharedRef_BaseVtable);
}
