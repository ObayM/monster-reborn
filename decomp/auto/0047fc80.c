#include "../decomp.h"

/* calls 0x47fcb0 when the value at [g_5f33e0+0x30] is >= [g_5f33bc+0x9f8]; ECX is passed through to the callee unchanged */
GAME_FN(0x47fc80, FASTCALL, uint32_t, sub_47fc80, (uint32_t ecx, uint32_t edx, uint32_t a, uint32_t b)) {
    uint32_t cur = FIELD(uint32_t, GAME_VAR(uint32_t, 0x5f33e0), 0x30);
    uint32_t lim = FIELD(uint32_t, GAME_VAR(uint32_t, Keys_Object), 0x9f8);
    if (cur >= lim) {
        return CALL(sub_47fcb0, ecx, a, b);
    }
    return GAME_VAR(uint32_t, Keys_Object);
}
