#include "../decomp.h"

/* Forwards arguments in a reordered layout to the main worker at 0x558880 */
GAME_FN(0x557de0, CDECLCALL, uint32_t, sub_557de0, (uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8)) {
    return CALL_CDECL(0x558880, a2, a1, a3, a4, a5, 1u, a6, a7, 0x10u, a8);
}
