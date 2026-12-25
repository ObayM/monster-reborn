#include "../decomp.h"

/* initializes a shared-reference wrapper with an optional intrusive circular-list link */
typedef struct SharedRef SharedRef;
struct SharedRef {
    void *vtbl;         /* 0x00 */
    uint32_t obj;       /* 0x04 */
    SharedRef *next;    /* 0x08 */
    SharedRef *prev;    /* 0x0c */
};
_Static_assert(offsetof(SharedRef, obj) == 4 && offsetof(SharedRef, next) == 8 && offsetof(SharedRef, prev) == 0xc, "SharedRef");

GAME_FN(0x422140, THISCALL, SharedRef *, SharedRef_InitLanGame, (SharedRef *self, uint32_t obj, uint32_t linked)) {
    self->obj = obj;
    self->vtbl = (void *)ADDR(SharedRef_LanGameVtable);
    if ((uint8_t)linked != 0) {
        self->prev = self;
        self->next = self;
    } else {
        self->prev = NULL;
        self->next = NULL;
    }
    return self;
}
