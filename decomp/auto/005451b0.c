#include "../decomp.h"

/* sets a byte field at offset 0x40 on the object */
GAME_FN(0x5451b0, THISCALL, void, Font_SetItalic, (uint32_t self, uint32_t value)) {
    *(uint8_t *)(self + 0x40) = (uint8_t)value;
}
