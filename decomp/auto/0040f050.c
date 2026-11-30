#include "../decomp.h"

/* returns a pointer to the 8-byte element at index of an array whose base is stored at self+4 */
GAME_FN(0x40f050, THISCALL, uint32_t, Array_GetAt_40f050, (uint8_t *self, int32_t index)) {
    return *(uint32_t *)(self + 4) + index * 8;
}
