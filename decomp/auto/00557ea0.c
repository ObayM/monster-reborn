#include "../decomp.h"

/* forwards ten arguments to Wipe_RowStripsRun with two arguments reordered and two constants inserted */
GAME_FN(0x557ea0, CDECLCALL, uint32_t, Wipe_RowsFromBottom8,
        (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5,
         uint32_t p6, uint32_t p7, uint32_t p8, uint32_t p9, uint32_t p10))
{
    return CALL(Wipe_RowStripsRun, p2, p1, p3, p4, p5, 0, p6, p7, 8, p8);
}
