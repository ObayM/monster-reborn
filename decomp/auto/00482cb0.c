#include "../decomp.h"

/* releases a reference to a shared object; the last holder deletes it */
typedef struct SharedRef SharedRef;
struct SharedRef {
    uint32_t vtbl;  /* 0x00 */
    uint32_t obj;   /* 0x04 */
    SharedRef *next; /* 0x08 */
    SharedRef *prev; /* 0x0c */
};
_Static_assert(offsetof(SharedRef, obj) == 4 && offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 0xc, "SharedRef");

GAME_FN(0x482cb0, THISCALL, void, SharedRef_Release_482cb0, (SharedRef *self)) {
    SharedRef *next = self->next;

    if (next == NULL) {
        self->obj = 0;
        return;
    }

    if (next == self) {
        uint32_t obj = self->obj;
        if (obj != 0) {
            CALL(Holder_ReleaseData, (void *)obj);
            CALL(sub_54a2d0, obj);
            self->prev = NULL;
            self->next = NULL;
            self->obj = 0;
            return;
        }
    } else {
        next->prev = self->prev;
        self->prev->next = self->next;
    }

    self->prev = NULL;
    self->next = NULL;
    self->obj = 0;
}
