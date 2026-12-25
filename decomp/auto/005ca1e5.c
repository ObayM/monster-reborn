#include "../decomp.h"

/* unhandled-exception filter: recognizes C++ exceptions, otherwise forwards to the previous filter */
GAME_FN(0x5ca1e5, STDCALL, uint32_t, Crt_CxxUnhandledExceptionFilter, (uint32_t param)) {
    uint32_t rec = *(uint32_t *)param;
    if (*(uint32_t *)rec == 0xE06D7363u &&
        *(uint32_t *)(rec + 0x10) == 3u &&
        *(uint32_t *)(rec + 0x14) == 0x19930520u) {
        return CALL_STD(AT_Crt_Terminate, param);
    }

    uint32_t fn = Crt_OldExceptionFilter;
    if (fn != 0 && CALL(Memory_IsValidCodePointer, fn) != 0) {
        return CALL_STD(Crt_OldExceptionFilter, param);
    }
    return 0;
}
