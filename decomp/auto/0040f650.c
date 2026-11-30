#include "../decomp.h"

/* returns param_1 plus 2 when the low 16 bits of sub_5be130's result are zero, else param_1 */
GAME_FN(0x40f650, CDECLCALL, int32_t, sub_40f650, (int32_t param_1)) {
    uint32_t v = CALL_CDECL(0x5be130);
    return param_1 + (((uint16_t)v != 0) ? 0 : 2);
}
