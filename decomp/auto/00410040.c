#include "../decomp.h"

/* sets an object's vtable pointer */
GAME_FN(0x410040, THISCALL, void, Object_SetVTable_410040, (void *self)) {
    FIELD(uint32_t, self, 0) = 0x5da584;
}
