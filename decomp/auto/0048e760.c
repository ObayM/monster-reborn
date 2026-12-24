#include "../decomp.h"

/* cleanup wrapper: forward (ecx, edx) to 0x48e780, then delete if the flag bit is set */
GAME_FN(0x48e760, FASTCALL, uint32_t, sub_48e760, (uint32_t self, uint32_t edx_in, uint32_t flags)) {
    CALL_FAST(0x48e780, self, edx_in);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
