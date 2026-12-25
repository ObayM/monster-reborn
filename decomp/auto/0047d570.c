#include "../decomp.h"

/* returns the dword at +0x54 if the flag byte at +0x3c is set, else 0 */
GAME_FN(0x47d570, THISCALL, uint32_t, AlbumScrollBar_GetValue, (uint8_t *self)) {
    if (*(uint8_t *)(self + 0x3c) != 0) {
        return *(uint32_t *)(self + 0x54);
    }
    return 0;
}
