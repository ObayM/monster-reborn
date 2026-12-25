#include "../decomp.h"

/* forwards its arguments to Wipe_SmearRowsRun with the first two swapped and an extra constant 1 */
GAME_FN(0x557f60, CDECLCALL, uint32_t, Wipe_SmearRows, (uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8)) {
    return CALL(Wipe_SmearRowsRun, a2, a1, a3, a4, a5, 1u, a6, a7, a8);
}
