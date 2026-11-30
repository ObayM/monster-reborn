#include "../decomp.h"

/* constructor: sets vtable 0x5dcdf4, calls 0x565520 on global object 0xa53718, then 0x565420 on this */
GAME_FN(0x565320, THISCALL, uint32_t, sub_565320, (uint32_t *self)) {
    uint32_t local_8[2];
    uint32_t *local_c;
    self[0] = 0x5dcdf4;
    local_c = self;
    CALL_THIS(0x565520, 0xa53718, local_8, &local_c);
    CALL_THIS(0x565420, self);
    return (uint32_t)self;
}
