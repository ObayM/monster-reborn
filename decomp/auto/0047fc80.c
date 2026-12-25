#include "../decomp.h"

/* calls PointerGlide_Start when the value at [g_5f33e0+0x30] is >= [g_5f33bc+0x9f8]; ECX is passed through to the callee unchanged */
GAME_FN(0x47fc80, FASTCALL, uint32_t, PointerGlide_StartIfKeysUsed, (uint32_t ecx, uint32_t edx, uint32_t arg1, uint32_t arg2)) {
    uint32_t still_frames = FIELD(uint32_t, (uint32_t)Mouse_Object, 0x30);
    uint32_t idle_frames = FIELD(uint32_t, (uint32_t)Keys_Object, 0x9f8);
    if (still_frames >= idle_frames) {
        return CALL(PointerGlide_Start, ecx, arg1, arg2);
    }
    return (uint32_t)Keys_Object;
}
