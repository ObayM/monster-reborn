#include "../decomp.h"

/* computes base + index * 0x24, where base is the pointer stored at this+8 */
GAME_FN(0x560360, THISCALL, uint32_t, Array_GetElem_560360, (uint32_t this_ptr, uint32_t index)) {
    uint32_t base = FIELD(uint32_t, this_ptr, 0x8);
    return base + index * 0x24;
}
