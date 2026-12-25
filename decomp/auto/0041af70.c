#include "../types/card_info.h"

/* tail-jumps to vtable slot 0x20 of the layout object the reference holds */
GAME_FN(0x41af70, THISCALL, uint32_t, TextLayoutRef_HasText, (TextLayoutRef *self)) {
    void *obj = self->layout.obj;
    uint32_t fn = FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x20);
    guest_shift(4);   /* a jmp */
    return CALL_THIS(fn, obj);
}
