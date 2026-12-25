#include "../decomp.h"

/* destructor path: restores the derived vtable, destroys the member at +0xc, then chains to the base ~exception */
GAME_FN(0x5c1bbe, THISCALL, uint32_t, ExceptionDerived_Dtor_5c1bbe, (void *self)) {
    *(uint32_t *)self = 0x5ddc64;
    CALL(RefString_Release, (char *)self + 0xc, 1);
    return CALL(exception_destructor, self);
}
