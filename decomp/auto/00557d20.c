#include "../decomp.h"

/* Forwards eight arguments, plus constants 0 and 0x10, to Wipe_ColumnStripsRun. */
GAME_FN(0x557d20, CDECLCALL, uint32_t, Wipe_ColumnsFromRight16,
        (uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4,
         uint32_t arg5, uint32_t arg6, uint32_t arg7, uint32_t arg8)) {
    return CALL(Wipe_ColumnStripsRun, arg2, arg1, arg3, arg4, arg5, 0, arg6, arg7, 0x10, arg8);
}
