#include "../decomp.h"

/* destructor: sets vtable, destroys member at +0x80, then calls base destructor */
GAME_FN(0x41aad0, THISCALL, uint32_t, sub_41aad0, (uint32_t *self)) {
    *self = 0x5da90c;
    CALL_THIS(0x544a40, (uint8_t *)self + 0x80);
    return CALL_THIS(0x4a9db0, self);
}
