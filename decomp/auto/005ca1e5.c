#include "../decomp.h"

/* unhandled-exception filter: recognizes C++ exceptions, otherwise forwards to the previous filter */
GAME_FN(0x5ca1e5, STDCALL, uint32_t, CxxUnhandledExceptionFilter_5ca1e5, (uint32_t param)) {
    uint32_t rec = *(uint32_t *)param;
    if (*(uint32_t *)rec == 0xE06D7363u &&
        *(uint32_t *)(rec + 0x10) == 3u &&
        *(uint32_t *)(rec + 0x14) == 0x19930520u) {
        return CALL_STD(AT_terminate_5c6eba, param);
    }

    uint32_t fn = GAME_VAR(uint32_t, 0xA53B44);
    if (fn != 0 && CALL(IsValidCodePointer_5ccde4, fn) != 0) {
        return CALL_STD(GAME_VAR(uint32_t, 0xA53B44), param);
    }
    return 0;
}
