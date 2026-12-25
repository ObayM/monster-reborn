#include "../types/card_info.h"

/* forwards one argument to virtual method slot 1 of the layout object the ref holds */
GAME_FN(0x41af20, THISCALL, uint32_t, TextLayoutRef_Create, (TextLayoutRef *self, uint32_t arg)) {
    void *obj = self->layout.obj;
    return CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 4), obj, arg);
}
