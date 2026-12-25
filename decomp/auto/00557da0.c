#include "../decomp.h"

/* forwards eight arguments, reordered, to Wipe_ColumnStripsRun */
GAME_FN(0x557da0, CDECLCALL, uint32_t, Wipe_ColumnsFromRight8,
        (uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
         uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8)) {
    return CALL(Wipe_ColumnStripsRun, a2, a1, a3, a4, a5, 0, a6, a7, 8, a8);
}
