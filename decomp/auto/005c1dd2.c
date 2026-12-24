#include "../decomp.h"

/* constructor: runs base constructor, installs vtable at 0x5ddc74, returns this */
GAME_FN(0x5c1dd2, THISCALL, uint32_t *, Ctor_5c1dd2, (uint32_t *self, uint32_t param)) {
    CALL_THIS(0x5c1c17, self, param);
    self[0] = 0x5ddc74;
    return self;
}
