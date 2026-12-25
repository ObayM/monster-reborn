#include "../decomp.h"

/* returns the element at index from an array stored at this+0x08 */
GAME_FN(0x566350, THISCALL, uint32_t, KeyBindings_GetDevice, (uint32_t *this_, int32_t index)) {
    return *(uint32_t *)((char *)this_ + 8 + index * 4);
}
