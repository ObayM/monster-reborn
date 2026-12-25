#include "../decomp.h"

/* sets the vtable pointer at [this] and tail-calls the initializer at Mutex_Release */
GAME_FN(0x54d450, THISCALL, uint32_t, sub_54d450, (uint32_t *this)) {
    *this = 0x5dcc90;
    return CALL(Mutex_Release, this);
}
