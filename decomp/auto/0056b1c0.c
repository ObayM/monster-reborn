#include "../decomp.h"

GAME_FN(0x56b1c0, CDECLCALL, void, Place_SetLink, (uint32_t param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4)) {
    uint32_t low = param_1 & 1;
    uint32_t idx = param_2 + ((param_1 >> 8) & 0xff) * 0x48 + low * 0x6a2;
    uint32_t off = idx * 2;
    *(uint16_t *)(ADDR(Place_LinkFrom) + off) = (uint16_t)param_3;
    *(uint16_t *)(ADDR(Place_LinkKind) + off) = (uint16_t)param_4;
}
