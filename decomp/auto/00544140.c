#include "../decomp.h"

/* releases a shared-ref style handle on a circular list; the last holder frees the object via Mem_Free */
typedef struct SharedHandle SharedHandle;
struct SharedHandle {
    uint32_t pad0;          /* 0x00 */
    void *obj;              /* 0x04 */
    uint32_t pad8;          /* 0x08 */
    uint32_t field_c;       /* 0x0c */
    SharedHandle *next;     /* 0x10 */
    SharedHandle *prev;     /* 0x14 */
};
_Static_assert(offsetof(SharedHandle, obj) == 4, "SharedHandle.obj");
_Static_assert(offsetof(SharedHandle, field_c) == 0xc, "SharedHandle.field_c");
_Static_assert(offsetof(SharedHandle, next) == 0x10, "SharedHandle.next");
_Static_assert(offsetof(SharedHandle, prev) == 0x14, "SharedHandle.prev");

GAME_FN(0x544140, THISCALL, void, SharedBuffer_Release, (SharedHandle *self)) {
    if (self->next) {
        if (self->next == self) {
            CALL(Mem_Free, self->obj);
        } else {
            self->next->prev = self->prev;
            self->prev->next = self->next;
        }
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->field_c = 0;
}
