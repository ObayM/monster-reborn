#include "../decomp.h"

/* invokes a two-byte-out method on the singleton at 0x5f6d78; the pushed ECX (the incoming this) is the scratch slot */
GAME_FN(0x4a9c00, THISCALL, uint32_t, sub_4a9c00, (uint32_t self)) {
    uint32_t scratch = self;
    return CALL_THIS(0x4ac2d0, 0x5f6d78u, (uint8_t *)&scratch + 3, (uint8_t *)&scratch + 2);
}
