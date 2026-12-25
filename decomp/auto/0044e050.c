#include "../types/std.h"

/* returns the object's data pointer at offset 4, falling back to a global default when NULL */
GAME_FN(0x44e050, THISCALL, uint32_t, SharedRef_GetNameText, (SharedRef *self)) {
    uint32_t text = (uint32_t)self->obj;
    if (text == 0) {
        text = ADDR(String_Empty);
    }
    return text;
}
