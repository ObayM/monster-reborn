#include "../decomp.h"

/* Sets the line height to match. */
GAME_FN(0x544b20, THISCALL, void, Font_SetHeight, (uint32_t self, uint32_t value)) {
    *(uint32_t *)(self + 0x24) = value;
    *(uint32_t *)(self + 0x38) = value;
}
