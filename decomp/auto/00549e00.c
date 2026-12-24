#include "../decomp.h"

/* destructor for an object holding a heap buffer: frees it, then optionally deletes the object itself */
typedef struct BufOwner BufOwner;
struct BufOwner {
    uint32_t *vtbl;     /* 0x00 */
    void *buf;          /* 0x04 */
    uint8_t ownsBuf;    /* 0x08 */
};
_Static_assert(offsetof(BufOwner, buf) == 4 && offsetof(BufOwner, ownsBuf) == 8, "BufOwner");

GAME_FN(0x549e00, THISCALL, BufOwner *, BufOwner_Destructor_549e00, (BufOwner *self, uint32_t flags)) {
    self->vtbl = (uint32_t *)0x5dca4c;

    if (self->buf != NULL && self->ownsBuf != 0) {
        CALL_CDECL(0x54a2d0, self->buf);
        self->ownsBuf = 0;
    }

    self->buf = NULL;

    if ((flags & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }

    return self;
}
