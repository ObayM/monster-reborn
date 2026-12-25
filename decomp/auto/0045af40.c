#include "../decomp.h"

/* thunk: forwards two arguments to a method on this->field_8 */
GAME_FN(0x45af40, THISCALL, uint32_t, Holder_CreateCleared, (uint32_t self, uint32_t a1, uint32_t a2, uint32_t a3)) {
    (void)a3;
    return CALL(Canvas_CreateCleared, FIELD(uint32_t, self, 0x8), a1, a2);
}
