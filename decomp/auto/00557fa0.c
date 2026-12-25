#include "../decomp.h"

/* forwards eight arguments in a reordered layout, with a constant 0, to Wipe_SmearRowsRun */
GAME_FN(0x557fa0, CDECLCALL, uint32_t, Wipe_SmearRowsBack,
        (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4,
         uint32_t p5, uint32_t p6, uint32_t p7, uint32_t p8))
{
    return CALL(Wipe_SmearRowsRun, p2, p1, p3, p4, p5, 0, p6, p7, p8);
}
