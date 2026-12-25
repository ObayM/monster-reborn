#include "../decomp.h"

/* sets a vtable pointer then delegates to the base destructor/cleanup routine */
GAME_FN(0x54b0f0, THISCALL, uint32_t, MouseState_Destruct, (uint32_t *this)) {
    this[0] = ADDR(MouseState_Vtable);
    return CALL(Mouse_Destruct, this);
}
