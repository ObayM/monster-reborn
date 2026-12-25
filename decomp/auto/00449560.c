#include "../decomp.h"

/* virtual call thunk: tail-calls vtable slot 1 of the subobject at self+0x140 (void return) */
GAME_FN(0x449560, THISCALL, uint32_t, FieldView_IsFading, (uint8_t *self)) {
    uint32_t obj = FIELD(uint32_t, self, 0x140);
    return CALL_THIS(FIELD(uint32_t, (void *)obj, 0x4), self + 0x140);
}
