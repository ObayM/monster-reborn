#include "../decomp.h"

/* returns the 32-bit field at offset 0x14 of this object */
GAME_FN(0x48fec0, THISCALL, uint32_t, StreamBuffer_GetOffset, (uint32_t self)) {
    return *(uint32_t *)(self + 0x14);
}
