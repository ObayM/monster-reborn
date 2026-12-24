#include "../decomp.h"

/* reads the 16-bit field at offset 0x24 of this and stores it through the output pointer */
GAME_FN(0x418b50, THISCALL, uint16_t *, GetField24_418b50, (uint32_t self, uint16_t *out)) {
    *out = *(uint16_t *)(self + 0x24);
    return out;
}
