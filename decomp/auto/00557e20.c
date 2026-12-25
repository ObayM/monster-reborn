#include "../decomp.h"

/* forwards to Wipe_RowStripsRun with its first two arguments swapped and a leading zero/0x10 in the middle */
GAME_FN(0x557e20, CDECLCALL, uint32_t, Wipe_RowsFromBottom16,
        (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4,
         uint32_t p5, uint32_t p6, uint32_t p7, uint32_t p8)) {
    return CALL(Wipe_RowStripsRun, p2, p1, p3, p4, p5, 0, p6, p7, 0x10, p8);
}
