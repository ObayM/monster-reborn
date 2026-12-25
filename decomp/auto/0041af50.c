#include "../types/card_info.h"

/* forwards a value to vtable slot 0x10 of the layout object the reference holds */
GAME_FN(0x41AF50, THISCALL, uint32_t, TextLayoutRef_GetStyle, (TextLayoutRef *self, uint32_t param)) {
    void *obj = self->layout.obj;
    uint32_t fn = FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x10);
    return CALL_THIS(fn, obj, param);
}
