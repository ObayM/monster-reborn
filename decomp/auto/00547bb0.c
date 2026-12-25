#include "../decomp.h"

/* getter: returns the dword at offset 0x210 of the object */
GAME_FN(0x547bb0, THISCALL, uint32_t, Joystick_GetButtonCount, (uint8_t *this_ptr)) {
    return FIELD(uint32_t, this_ptr, 0x210);
}
