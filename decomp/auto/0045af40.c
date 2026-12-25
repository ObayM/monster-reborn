#include "../decomp.h"

/* thunk: forwards two arguments to a method on the object at holder+8 */
GAME_FN(0x45af40, THISCALL, uint32_t, Holder_CreateCleared, (uint32_t holder, uint32_t a1, uint32_t a2, uint32_t a3)) {
    (void)a3;
    return CALL(Canvas_CreateCleared, FIELD(void *, holder, 8), a1, a2);
}
