#include "../decomp.h"

/* constructor: sets vtable 0x5dcdf4, calls Map_InsertUnique_565520 on global object 0xa53718, then Timer_Reset_565420 on this */
GAME_FN(0x565320, THISCALL, uint32_t, sub_565320, (uint32_t *self)) {
    uint32_t local_8[2];
    uint32_t *local_c;
    self[0] = 0x5dcdf4;
    local_c = self;
    CALL(Map_InsertUnique_565520, 0xa53718, local_8, &local_c);
    CALL(Timer_Reset_565420, self);
    return (uint32_t)self;
}
