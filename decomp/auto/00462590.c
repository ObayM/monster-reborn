#include "../decomp.h"

/* returns the 32-bit field at offset 0x9c of this object */
GAME_FN(0x462590, THISCALL, uint32_t, Panel_GetMouse, (uint32_t self)) {
    return *(uint32_t *)(self + 0x9c);
}
