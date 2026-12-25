#include "../decomp.h"

/* returns the dword field at offset 0x208 of the object */
GAME_FN(0x547850, THISCALL, uint32_t, Pad_GetButtonCount, (void *self)) {
    return FIELD(uint32_t, self, 0x208);
}
