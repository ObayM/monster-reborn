#include "../decomp.h"

/* A bit per card pack: only the ones up to this edition. */
GAME_FN(0x5bea40, CDECLCALL, uint32_t, CardPack_GetMask, (void)) {
    uint32_t edition = CALL(Edition_Get);
    return (edition & 0xffff0000) | ((1u << (edition & 0x1f)) & 0xffff);
}
