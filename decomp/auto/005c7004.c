#include "../decomp.h"

/* CRT-style initterm: runs an optional hook, then two initializer table ranges */
GAME_FN(0x5c7004, CDECLCALL, uint32_t, Crt_RunInitializers, (void)) {
    uint32_t hook = Crt_InitHook;
    if (hook)
        CALL_CDECL(hook);
    CALL(Crt_CallAllPtrs, ADDR(Crt_ConstructorTable), 0x5eb3fc);
    return CALL(Crt_CallAllPtrs, ADDR(Crt_InitializerTable), 0x5eb3e4);
}
