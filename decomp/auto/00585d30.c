#include "../decomp.h"

/* calls sub_578b60 with a flag derived from bit 0 at offset 2, then clears the low 16 bits of the result */
GAME_FN(0x585d30, CDECLCALL, uint32_t, sub_585d30, (uint8_t *param_1)) {
    uint32_t arg1 = 1 - (*(uint8_t *)(param_1 + 2) & 1);
    return CALL_CDECL(0x578b60, arg1, 2) & 0xffff0000u;
}
