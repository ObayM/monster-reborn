#include "../decomp.h"

/* adjusts `this` by -4 and tail-calls the real implementation */
GAME_FN(0x54d3b0, THISCALL, uint32_t, sub_54d3b0, (uint32_t self, uint32_t arg)) {
    return CALL_THIS(0x54bef0, self - 4, arg);
}
