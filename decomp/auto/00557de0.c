#include "../decomp.h"

/* Forwards arguments in a reordered layout to the main worker at Wipe_RowStripsRun */
GAME_FN(0x557de0, CDECLCALL, uint32_t, Wipe_RowsFromTop16, (uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8)) {
    return CALL(Wipe_RowStripsRun, a2, a1, a3, a4, a5, 1u, a6, a7, 0x10u, a8);
}
