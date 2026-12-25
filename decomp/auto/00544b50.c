#include "../decomp.h"

/* stores a value at offset 0x20 of the object */
GAME_FN(0x544b50, THISCALL, void, Font_SetBackColor, (int this, uint32_t value)) {
    *(uint32_t *)(this + 0x20) = value;
}
