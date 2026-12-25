#include "../types/field_view.h"

/* virtual call thunk: tail-calls vtable slot 1 of the fade subobject (void return) */
GAME_FN(0x449560, THISCALL, uint32_t, FieldView_IsFading, (FieldView *self)) {
    return VCALL(&self->fade, 0x04);
}
