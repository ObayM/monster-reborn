#include "../decomp.h"

/* sets vtable then walks a range in the global container at 0xa53718 and erases it */
GAME_FN(0x565380, THISCALL, uint32_t, sub_565380_565380, (uint32_t *self)) {
    uint32_t local_c;
    uint32_t local_8;
    uint32_t local_4;
    uint32_t end, begin;

    *self = 0x5dcdf4;
    local_c = (uint32_t)self;
    end = CALL_THIS(0x5661f0, 0xa53718, &local_4 == 0 ? 0 : (uint32_t)&local_c);
    begin = CALL_THIS(0x5661a0, 0xa53718, (uint32_t)&local_c);
    local_8 = begin;
    while (local_8 != end) {
        CALL_THIS(0x566030, (uint32_t)&local_8);
    }
    return CALL_THIS(0x565650, 0xa53718, (uint32_t)&local_4, begin, end);
}
