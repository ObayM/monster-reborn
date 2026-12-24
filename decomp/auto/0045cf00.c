#include "../decomp.h"

/* Calls a cleanup method and then tail-calls another method on the same object */
GAME_FN(0x45cf00, THISCALL, uint32_t, sub_45cf00, (void *self)) {
    CALL_THIS(0x45cf10, self);
    return CALL_THIS(0x45cf30, self);
}
