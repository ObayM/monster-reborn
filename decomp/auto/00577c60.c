#include "../decomp.h"

/* tests whether bit (p1*16 + p2) of field 0xe is set */
GAME_FN(0x577c60, CDECLCALL, uint32_t, Flag_HasBit_577c60, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    uint32_t mask = 1u << (((param_2 << 4) + param_3) & 31);
    uint32_t v = CALL_CDECL(0x576960, param_1, mask, 0xe, 0);
    return (v & mask) != 0;
}
