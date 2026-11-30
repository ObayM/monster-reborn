#include "../decomp.h"

/* sets a vtable pointer then delegates to the base destructor/cleanup routine */
GAME_FN(0x54b0f0, THISCALL, void, sub_54b0f0, (uint32_t *this)) {
    this[0] = 0x5dca78;
    CALL_THIS(0x54ae10, this);
}
