#include "../decomp.h"

/* returns param_1 plus 2 when the low 16 bits of Language_Get's result are zero, else param_1 */
GAME_FN(0x40f650, CDECLCALL, int32_t, sub_40f650, (int32_t param_1)) {
    uint32_t v = CALL(Language_Get);
    return param_1 + (((uint16_t)v != 0) ? 0 : 2);
}
