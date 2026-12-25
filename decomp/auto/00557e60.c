#include "../decomp.h"

/* Forwards eight arguments, reordered, plus constants 1 and 8, to Wipe_RowStripsRun. */
GAME_FN(0x557e60, CDECLCALL, uint32_t, Wipe_RowsFromTop8,
        (uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4,
         uint32_t arg5, uint32_t arg6, uint32_t arg7, uint32_t arg8)) {
    return CALL(Wipe_RowStripsRun, arg2, arg1, arg3, arg4, arg5, 1, arg6, arg7, 8, arg8);
}
