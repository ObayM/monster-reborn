#include "../types/card_info.h"

/* tail-jumps to vtable slot 0x8 of the layout object the ref holds */
GAME_FN(0x41af30, THISCALL, uint32_t, TextLayoutRef_DeleteTarget, (TextLayoutRef *self)) {
    void *obj = self->layout.obj;
    uint32_t vtbl = FIELD(uint32_t, obj, 0);
    uint32_t fn = FIELD(uint32_t, vtbl, 0x8);
    guest_shift(4);   /* a jmp */
    return CALL_THIS(fn, obj);
}
