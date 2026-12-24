#include "../decomp.h"

/* stores a value at +0x10, resets +0x14 to -1, calls helper, then invokes vtable slot 0x28 */
GAME_FN(0x43e0a0, THISCALL, uint32_t, sub_43e0a0_43e0a0, (void *self, uint32_t value)) {
    FIELD(uint32_t, self, 0x14) = 0xffffffff;
    FIELD(uint32_t, self, 0x10) = value;
    CALL_CDECL(0x5bfcc0, value);
    return CALL_THIS(FIELD(uint32_t, FIELD(void *, self, 0), 0x28), self);
}
