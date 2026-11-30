#include "../decomp.h"

/* if enabled, destroy the owned object through its vtable[0] (deleting destructor) */
GAME_FN(0x55d560, THISCALL, void, sub_55d560, (char *self)) {
    if (*self != '\0' && *(void **)(self + 4) != 0) {
        void *obj = *(void **)(self + 4);
        CALL_THIS(((uint32_t *)obj)[0], obj, 1);
    }
}
