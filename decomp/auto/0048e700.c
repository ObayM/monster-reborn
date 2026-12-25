#include "../decomp.h"

/* constructor: an empty vector, filled by 48e7f0 */
GAME_FN(0x48e700, THISCALL, uint8_t *, Create_48e700, (uint8_t *self, uint32_t a))
{
    self[8] = a;
    FIELD(uint32_t, self, 0xc) = 0;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0) = 0x5dbdf4;
    CALL(Module_LoadFromPath, self, a);
    return self;
}
