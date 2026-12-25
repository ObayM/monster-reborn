#include "../decomp.h"

/* writes two 16-bit values into two tables indexed by a computed slot */
GAME_FN(0x56b1c0, CDECLCALL, void, sub_56b1c0, (uint32_t param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4)) {
    uint32_t low = param_1 & 1;
    uint32_t idx = param_2 + ((param_1 >> 8) & 0xff) * 0x48 + low * 0x6a2;
    uint32_t off = idx * 2;
    *(uint16_t *)(Place_LinkFrom + off) = (uint16_t)param_3;
    *(uint16_t *)(Place_LinkKind + off) = (uint16_t)param_4;
}
