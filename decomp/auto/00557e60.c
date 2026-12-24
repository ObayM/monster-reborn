#include "../decomp.h"

/* forwards eight arguments to 0x558880 with reordering and inserted constants */
GAME_FN(0x557e60, CDECLCALL, uint32_t, sub_557e60, (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5, uint32_t p6, uint32_t p7, uint32_t p8)) {
    return CALL_CDECL(0x558880, p2, p1, p3, p4, p5, 1u, p6, p7, 8u, p8);
}
