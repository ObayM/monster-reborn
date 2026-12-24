#include "../decomp.h"

/* sets the vtable pointer and tail-calls the base constructor */
GAME_FN(0x4a4c10, THISCALL, uint32_t, sub_4a4c10, (uint32_t *self)) {
    self[0] = 0x5dc694;
    return CALL_THIS(0x4a4c20, self);
}
