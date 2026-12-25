#include "../decomp.h"

/* exception handling filter/cleanup helper (MSVC 6 style), dispatches to handler tables */
GAME_FN(0x5c64e4, CDECLCALL, uint32_t, Exception_HandleFrame,
        (uint32_t *param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4,
         uint32_t *param_5, uint32_t param_6, uint32_t param_7, uint32_t param_8))
{
    if (param_5[0] != 0x19930520u) {
        CALL(Crt_Inconsistency);
    }
    if ((*(uint8_t *)((uint8_t *)param_1 + 4) & 0x66) != 0) {
        if (param_5[1] != 0 && param_6 == 0) {
            CALL(Exception_UnwindToState, param_2, param_4, (uint32_t)param_5, 0xffffffffu);
        }
    } else {
        if (param_5[3] != 0) {
            if (param_1[0] == 0xe06d7363u && param_1[5] > 0x19930520u) {
                uint32_t fn = *(uint32_t *)(param_1[7] + 8);
                if (fn != 0) {
                    uint32_t r = CALL_CDECL(fn, (uint32_t)param_1, param_2, param_3,
                                            param_4, (uint32_t)param_5, param_6, param_7,
                                            param_8 & 0xff);
                    return r;
                }
            }
            CALL(Exception_FindCatch, (uint32_t)param_1, param_2, param_3, param_4,
                       (uint32_t)param_5, param_8, param_6, param_7);
        }
    }
    return 1;
}
