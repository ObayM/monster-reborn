#include "../decomp.h"

/* sets the object's vtable pointer */
GAME_FN(0x41aed0, THISCALL, void, sub_41aed0, (void *self)) {
    *(uint32_t *)self = 0x5da8dc;
}
