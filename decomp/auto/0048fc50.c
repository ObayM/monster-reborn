#include "../decomp.h"

/* returns the 32-bit field at offset 0x1c of this object */
GAME_FN(0x48fc50, THISCALL, uint32_t, StreamBuffer_GetSize, (uint32_t self)) {
    return *(uint32_t *)(self + 0x1c);
}
