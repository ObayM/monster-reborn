#include "../decomp.h"

/* forwards eight arguments, plus constants 1 and 8, to Wipe_ColumnStripsRun */
GAME_FN(0x557d60, CDECLCALL, uint32_t, Wipe_ColumnsFromLeft8, (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5, uint32_t p6, uint32_t p7, uint32_t p8)) {
    return CALL(Wipe_ColumnStripsRun, p2, p1, p3, p4, p5, 1, p6, p7, 8, p8);
}
