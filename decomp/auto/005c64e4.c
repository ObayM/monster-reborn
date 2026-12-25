#include "../decomp.h"

/* exception handling filter/cleanup helper (MSVC 6 style), dispatches to handler tables */
GAME_FN(0x5c64e4, CDECLCALL, uint32_t, Exception_HandleFrame,
        (uint32_t *record, uint32_t frame, uint32_t context, uint32_t dispatcher,
         uint32_t *scope_table, uint32_t arg6, uint32_t arg7, uint32_t arg8))
{
    if (scope_table[0] != 0x19930520u) {
        CALL(Crt_Inconsistency);
    }
    if (FIELD(uint8_t, record, 4) & 0x66) {
        if (scope_table[1] != 0 && arg6 == 0) {
            CALL(Exception_UnwindToState, frame, dispatcher, (uint32_t)scope_table, 0xffffffffu);
        }
    } else {
        if (scope_table[3] != 0) {
            if (record[0] == 0xe06d7363u && record[5] > 0x19930520u) {
                uint32_t handler = *(uint32_t *)(record[7] + 8);
                if (handler != 0) {
                    return CALL_CDECL(handler, (uint32_t)record, frame, context, dispatcher,
                                      (uint32_t)scope_table, arg6, arg7, arg8 & 0xff);
                }
            }
            CALL(Exception_FindCatch, (uint32_t)record, frame, context, dispatcher,
                 (uint32_t)scope_table, arg8, arg6, arg7);
        }
    }
    return 1;
}
