#include "../decomp.h"

/* a pointer that shares its object with others on a circular list; the last one to let go frees it */
typedef struct SharedRef SharedRef;
struct SharedRef {
    void **vtbl;        /* 0x00 */
    uint32_t obj;       /* 0x04 */
    SharedRef *next;    /* 0x08  NULL when not sharing */
    SharedRef *prev;    /* 0x0c */
};
_Static_assert(offsetof(SharedRef, obj) == 4 && offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 0xc, "SharedRef");

GAME_FN(0x421fb0, THISCALL, void, SharedRef_Release_421fb0, (SharedRef *self)) {
    if (self->next == NULL) {
        self->obj = 0;
        return;
    }
    if (self->next == self) {
        uint32_t obj = self->obj;
        if (obj != 0) {
            CALL_THIS(0x422030, obj);
            CALL_CDECL(0x54a2d0, obj);
            self->prev = NULL;
            self->next = NULL;
            self->obj = 0;
            return;
        }
    } else {
        uint32_t prev = (uint32_t)self->prev;
        self->next->prev = (SharedRef *)prev;
        uint32_t next = (uint32_t)self->next;
        FIELD(SharedRef *, (void *)prev, 0x08) = (SharedRef *)next;
    }
    self->prev = NULL;
    self->next = NULL;
    self->obj = 0;
}
