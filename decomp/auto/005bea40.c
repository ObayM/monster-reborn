#include "../decomp.h"

GAME_FN(0x5bea40, CDECLCALL, uint32_t, CardPack_GetMask, (void)) {
    uint32_t v = CALL(Edition_Get);
    uint32_t edx = 1u << (v & 0x1f);
    return (v & 0xffff0000u) | (edx & 0xffffu);
}
