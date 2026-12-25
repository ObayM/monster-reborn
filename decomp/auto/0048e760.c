#include "../decomp.h"

/* cleanup wrapper: forward (ecx, edx) to RefObj_Cleanup, then delete if the flag bit is set */
GAME_FN(0x48e760, FASTCALL, uint32_t, sub_48e760, (uint32_t self, uint32_t edx_in, uint32_t flags)) {
    CALL_FAST(AT_RefObj_Cleanup, self, edx_in);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
