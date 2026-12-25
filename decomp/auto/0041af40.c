#include "../types/card_info.h"

/* tail-jumps to vtable slot 0xc of the layout object the reference holds */
GAME_FN(0x41af40, THISCALL, uint32_t, TextLayoutRef_CopyFrom, (TextLayoutRef *self)) {
    void *obj = self->layout.obj;
    uint32_t fn = FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0xc);
    guest_shift(4);   /* a jmp */
    return CALL_THIS(fn, obj);
}
