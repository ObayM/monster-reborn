#include "../decomp.h"

/* sets field 0x1c of the object */
GAME_FN(0x544b40, THISCALL, uint32_t, Font_SetShadowColor, (void *self, uint32_t value)) {
    FIELD(uint32_t, self, 0x1c) = value;
    return value;
}
