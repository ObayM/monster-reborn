#include "../decomp.h"

/* sets field 0x38 of the object */
GAME_FN(0x544b60, THISCALL, void, Font_SetLineHeight, (uint32_t self, uint32_t value)) {
    *(uint32_t *)(self + 0x38) = value;
}
