#include "../decomp.h"

/* constructor: runs base-class init on this, then installs this class's vtable */
GAME_FN(0x5c1cea, THISCALL, void *, sub_5c1cea, (void *self, uint32_t arg)) {
    CALL_THIS(0x5c1c17, self, arg);
    FIELD(void *, self, 0) = (void *)0x5ddc44;
    return self;
}
