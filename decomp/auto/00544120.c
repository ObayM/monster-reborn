#include "../decomp.h"

typedef struct SharedRef SharedRef;
struct SharedRef {
    void **vtbl;        /* 0x00 */
    void **obj;         /* 0x04 */
    SharedRef *next;    /* 0x08 */
    SharedRef *prev;    /* 0x0c */
};
_Static_assert(offsetof(SharedRef, vtbl) == 0 && offsetof(SharedRef, obj) == 4 && offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 0xc, "SharedRef");

/* releases current reference and takes ownership of a new object if non-null */
GAME_FN(0x544120, THISCALL, void, SharedRef_Set_544120, (SharedRef *self, void **obj)) {
    CALL_THIS(self->vtbl[1], self);
    if (obj) {
        self->obj = obj;
        self->prev = self;
        self->next = self;
    }
}
