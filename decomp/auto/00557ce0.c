#include "../decomp.h"

/* forwards eight arguments, plus constants 1 and 0x10, to 0x558600 */
GAME_FN(0x557ce0, CDECLCALL, uint32_t, sub_557ce0, (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5, uint32_t p6, uint32_t p7, uint32_t p8)) {
    return CALL_CDECL(0x558600, p2, p1, p3, p4, p5, 1, p6, p7, 0x10, p8);
}
