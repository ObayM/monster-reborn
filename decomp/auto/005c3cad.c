#include "../decomp.h"

/* Steps param_1 by subtracting param_2 and invokes param_4 repeatedly while param_3 is nonnegative */
GAME_FN(0x5c3cad, STDCALL, void, Array_UnwindDestruct, (uint32_t param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4)) {
    for (;;) {
        param_3--;
        if ((int32_t)param_3 < 0)
            break;
        param_1 -= param_2;
        CALL_CDECL(param_4);
    }
}
