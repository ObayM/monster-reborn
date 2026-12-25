#include "../decomp.h"

/* destructor for a small object: releases an owned buffer and optionally frees itself */
typedef struct Obj_4a06d0 Obj_4a06d0;
struct Obj_4a06d0 {
    uint32_t vtbl;   /* 0x00 */
    uint32_t buf;    /* 0x04 */
    uint8_t  owned;  /* 0x08 */
};
_Static_assert(offsetof(Obj_4a06d0, vtbl) == 0x00 &&
               offsetof(Obj_4a06d0, buf) == 0x04 &&
               offsetof(Obj_4a06d0, owned) == 0x08, "Obj_4a06d0");

GAME_FN(0x4a06d0, THISCALL, uint32_t, OwnedArray_DeleteRows, (Obj_4a06d0 *self, uint32_t flags)) {
    uint32_t buf = self->buf;

    self->vtbl = ADDR(OwnedArray_RowsVtable);

    if (buf != 0 && self->owned != 0) {
        CALL(Mem_Free, buf);
        self->owned = 0;
    }

    self->buf = 0;

    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }

    return (uint32_t)self;
}
