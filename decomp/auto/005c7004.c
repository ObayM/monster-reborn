#include "../decomp.h"

/* CRT-style initterm: runs an optional hook, then two initializer table ranges */
GAME_FN(0x5c7004, CDECLCALL, uint32_t, Crt_RunInitializers, (void)) {
    uint32_t hook = GAME_VAR(uint32_t, 0x5f0c58);
    if (hook)
        CALL_CDECL(hook);
    CALL(Crt_CallAllPtrs, 0x5eb3e8, 0x5eb3fc);
    return CALL(Crt_CallAllPtrs, 0x5eb000, 0x5eb3e4);
}
