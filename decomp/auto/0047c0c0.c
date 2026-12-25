#include "../decomp.h"

/* returns a pointer to a member subobject at offset 0x3d4 of this */
GAME_FN(0x47c0c0, THISCALL, uint32_t, JapaneseTextBox_GetSurface, (uint8_t *self)) {
    return (uint32_t)(self + 0x3d4);
}
