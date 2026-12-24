#include "../decomp.h"

/* destructor of an exception-derived class: installs its vtable, cleans up the member at +0xc, then chains to ~exception */
GAME_FN(0x5c1d5c, THISCALL, uint32_t, ExceptionDerived_Dtor_5c1d5c, (void *self)) {
    FIELD(uint32_t, self, 0) = 0x5ddc64;
    uint32_t prev = CALL_THIS(0x402850, (uint8_t *)self + 0xc, 1u);
    uint32_t has_buf = FIELD(uint32_t, self, 8);
    uint32_t base_ret = CALL_THIS(0x5c604c, self);
    return has_buf ? base_ret : prev;
}
