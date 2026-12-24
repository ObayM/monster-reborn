#include "../decomp.h"

/* destructor path: restores the derived vtable, destroys the member at +0xc, then chains to the base ~exception */
GAME_FN(0x5c1bbe, THISCALL, uint32_t, ExceptionDerived_Dtor_5c1bbe, (void *self)) {
    uint32_t r, has, r2;

    *(uint32_t *)self = 0x5ddc64;
    r = CALL_THIS(0x402850, (char *)self + 0xc, 1);
    has = FIELD(uint32_t, self, 8);
    r2 = CALL_THIS(0x5c604c, self);
    return has != 0 ? r2 : r;
}
