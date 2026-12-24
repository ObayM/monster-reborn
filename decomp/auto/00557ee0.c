#include "../decomp.h"

/* forwards eight arguments in a reordered layout, with a constant 1, to 0x557fe0 */
GAME_FN(0x557ee0, CDECLCALL, uint32_t, sub_557ee0,
        (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4,
         uint32_t p5, uint32_t p6, uint32_t p7, uint32_t p8)) {
    return CALL_CDECL(0x557fe0, p2, p1, p3, p4, p5, 1, p6, p7, p8);
}
