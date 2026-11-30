#include "../decomp.h"

/* scalar-deleting destructor: releases owned object if flag set, optionally frees self */
GAME_FN(0x40f0a0, THISCALL, void *, Obj_ScalarDelete_40f0a0, (uint8_t *self, uint32_t flags)) {
    if (*self != 0) {
        void **obj = FIELD(void **, self, 4);
        if (obj) {
            CALL_THIS(((uint32_t *)*obj)[0], obj, 1);
        }
    }
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
