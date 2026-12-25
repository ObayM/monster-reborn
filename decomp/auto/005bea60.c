#include "../decomp.h"

GAME_FN(0x5bea60, CDECLCALL, uint32_t, CardPack_GetMaskUpTo, (void)) {
    uint32_t v = CALL(Edition_Get);
    return (1u << ((v + 1) & 0x1f)) - 1;
}
