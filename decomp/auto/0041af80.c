#include "../types/card_info.h"

/* forwards three arguments to vtable slot 0x24 of the layout object the reference holds */
GAME_FN(0x41af80, THISCALL, uint32_t, TextLayoutRef_Commit,
        (TextLayoutRef *self, uint32_t arg1, uint32_t arg2, uint32_t arg3)) {
    void *obj = self->layout.obj;
    uint32_t fn = FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x24);
    return CALL_THIS(fn, obj, arg1, arg2, arg3);
}
