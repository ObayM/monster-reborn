#include "../decomp.h"

/* keeps its settings and starts */
GAME_FN(0x4a8cd0, THISCALL, uint32_t, Display_SetMode, (uint8_t *self, uint32_t a, uint32_t b, uint32_t c, uint32_t d))
{
    if (b) FIELD(uint32_t, self, 0x10) = b;
    if (c) FIELD(uint32_t, self, 0x14) = c;
    FIELD(uint32_t, self, 0x18) = d ? d : 0x10;
    CALL(Display_ChangeMode, self, a);
    return 0;
}
