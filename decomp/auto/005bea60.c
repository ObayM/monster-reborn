#include "../decomp.h"

/* The bits of every pack up to and including this edition. */
GAME_FN(0x5bea60, CDECLCALL, uint32_t, CardPack_GetMaskUpTo, (void)) {
    uint32_t edition = CALL(Edition_Get);
    return (1u << ((edition + 1) & 0x1f)) - 1;
}
