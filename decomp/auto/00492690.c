#include "../decomp.h"

/* adjusts the this pointer by the 32-bit value stored just before it, then tail-calls 0x4926a0 */
GAME_FN(0x492690, THISCALL, uint32_t, sub_492690, (uint32_t self)) {
    uint32_t adjusted = self - *(uint32_t *)(self - 4);
    return CALL_THIS(0x4926a0, adjusted);
}
