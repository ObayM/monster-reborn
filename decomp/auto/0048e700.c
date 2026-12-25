#include "../decomp.h"

/* constructor: an empty vector, filled by 48e7f0 */
GAME_FN(0x48e700, THISCALL, uint8_t *, Module_Construct, (uint8_t *self, uint32_t a))
{
    self[8] = a;
    FIELD(uint32_t, self, 0xc) = 0;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0) = ADDR(Module_Vtable);
    CALL(Module_Load, self, a);
    return self;
}
