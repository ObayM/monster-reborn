#include "../decomp.h"

/* sets the vtable of self, then erases all entries in the global container 0xa53718 matching key self */
GAME_FN(0x565380, THISCALL, uint32_t, sub_565380_565380, (uint32_t *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *key  = (uint32_t *)(frame + 0x8);   /* E-0xc: key slot, holds self */
    uint32_t *iter = (uint32_t *)(frame + 0xc);   /* E-0x8: loop iterator */
    uint32_t *out  = (uint32_t *)(frame + 0x10);  /* E-0x4: output of Tree_EraseRange */
    uint32_t end;
    uint32_t begin;

    *self = 0x5dcdf4;
    *key = (uint32_t)self;

    end = CALL_THIS(0x5661f0, 0xa53718, (uint32_t)key);
    begin = CALL_THIS(0x5661a0, 0xa53718, (uint32_t)key);
    *iter = begin;
    while (*iter != end) {
        CALL_THIS(0x566030, (uint32_t)iter);
    }
    return CALL_THIS(0x565650, 0xa53718, (uint32_t)out, begin, end);
}
