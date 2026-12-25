#include "../decomp.h"

/* cleanup wrapper: forward (ecx, edx) to Module_Destruct, then delete if the flag bit is set */
GAME_FN(0x48e760, FASTCALL, uint32_t, Module_Delete, (uint32_t self, uint32_t edx_in, uint32_t flags)) {
    CALL_FAST(AT_Module_Destruct, self, edx_in);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
