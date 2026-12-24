#include "../decomp.h"

GAME_FN(0x57f550, CDECLCALL, int32_t, sub_57f550, (uint8_t *param)) {
    uint32_t v = *(uint16_t *)(param + 2);
    v &= 0x3000;
    return (v == 0x2000) ? 2 : 1;
}
