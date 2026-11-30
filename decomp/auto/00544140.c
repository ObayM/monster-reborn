#include "../decomp.h"

/* releases a shared-ref style handle on a circular list; last holder frees the object via 0x54a2d0 */
typedef struct SharedHandle SharedHandle;
struct SharedHandle {
    uint32_t pad0;          /* 0x00 */
    void *obj;              /* 0x04 */
    uint32_t pad8;          /* 0x08 */
    uint32_t field_c;       /* 0x0c */
    SharedHandle *next;     /* 0x10 */
    SharedHandle *prev;     /* 0x14 */
};
_Static_assert(offsetof(SharedHandle, obj) == 4 && offsetof(SharedHandle, field_c) == 0xc && offsetof(SharedHandle, next) == 0x10 && offsetof(SharedHandle, prev) == 0x14, "SharedHandle");

GAME_FN(0x544140, THISCALL, void, SharedHandle_Release_544140, (SharedHandle *self)) {
    if (self->next) {
        if (self->next == self) {
            CALL_CDECL(0x54a2d0, self->obj);
            self->prev = NULL;
            self->next = NULL;
            self->obj = NULL;
            self->field_c = 0;
            return;
        }
        self->next->prev = self->prev;
        self->prev->next = self->next;
        self->prev = NULL;
        self->next = NULL;
    }
    self->obj = NULL;
    self->field_c = 0;
}
