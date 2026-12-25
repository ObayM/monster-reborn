#include "../decomp.h"

GAME_FN(0x5c8482, CDECLCALL, uint32_t, Args_GetU64Low, (uint32_t *pos)) {
    uint32_t at = *pos;
    *pos = at + 8;
    return *(uint32_t *)at;
}
